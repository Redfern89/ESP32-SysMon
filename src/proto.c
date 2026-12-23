/*
 * This file is part of ESP32-SysMon.
 *
 * ESP32-SysMon is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 * License text: https://www.gnu.org/licenses/gpl-3.0.html
 */
#include "proto.h"

bool read_usb_data(uint8_t **rx_buffer, size_t **rx_position) {
	static uint8_t rx_buf[RX_BUFFER_SIZE];
	static size_t rx_pos = 0;
	
	if (rx_pos >= RX_BUFFER_SIZE) {
		rx_pos = 0;
	}

	int rx_length = usb_serial_jtag_read_bytes(rx_buf + rx_pos, RX_BUFFER_SIZE - rx_pos, pdMS_TO_TICKS(100));

	if (rx_length > 0) {
		rx_pos += rx_length;
		*rx_buffer = rx_buf;
		*rx_position = &rx_pos;
		return true;
	}

	return false;
}

bool parse_tlv(uint8_t *buf, size_t *pos, tlv_packet_t *data) {
	while (*pos >= TLV_MIN_BYTES) {

		if (buf[SYNC1_IDX] != TLV_SYNC1 || buf[SYNC2_IDX] != TLV_SYNC2) { // A magic header 0x55, 0xAA
			memmove(buf, &buf[1], *pos - 1);
			(*pos)--;
			continue;
		}

		uint8_t tag = buf[TAG_IDX];
		uint16_t len = ((uint16_t)buf[TAG_LEN_IDX1] << 8) | buf[TAG_LEN_IDX2];

		if (tag < 0x01 || tag > 0x0A) {
			memmove(buf, &buf[1], *pos - 1);
			(*pos)--;
			continue;
		}

		if (TLV_MIN_BYTES + len > RX_BUFFER_SIZE) {
			memmove(buf, &buf[2], *pos - 2);
			*pos -= 2;
			continue;
		}

		if (*pos < (size_t)(TLV_MIN_BYTES + len)) {
			break;
		}


		size_t total_len = TLV_MIN_BYTES + len;
		if (*pos < total_len) break;

		uint8_t recv_crc8 = buf[total_len -1];
		uint8_t calc_crc8 = calc_crc8_le(buf, total_len -1);

		if (recv_crc8 != calc_crc8) {
			memmove(buf, &buf[2], *pos - 2);
			*pos -= 2;
			continue;
		}

		data->tag = tag;
		data->len = len;
		data->val = &buf[PAYLOAD_IDX];
		data->crc8 = recv_crc8;

		return true;
	}

	return false;
}

bool tlv_next(uint8_t *buf, size_t *pos, const tlv_packet_t *data) {
	size_t packet_size = TLV_MIN_BYTES + data->len;
	if (*pos >= packet_size) {
		size_t remaining = *pos - packet_size;
		if (remaining > 0) {
			memmove(buf, buf + packet_size, remaining);
		}
		*pos = remaining;

		return true;
	}

	return false;
}

bool tlv_read_bool_entry(const tlv_packet_t *pkt, size_t *offset, bool *out) {
	if (*offset + 1 > pkt->len) return false;
	
	*out = (bool)pkt->val[*offset];
	*offset += 1;

	return true;
}

bool tlv_read_i8_entry(const tlv_packet_t *pkt, size_t *offset, int8_t *out) {
	if (*offset + 1 > pkt->len) return false;
	
	*out = (int8_t)pkt->val[*offset];
	*offset += 1;

	return true;
}

bool tlv_read_i16_entry(const tlv_packet_t *pkt, size_t *offset, int16_t *out) {
	if (*offset + 2 > pkt->len) return false;
	
	const uint8_t *p = &pkt->val[*offset];
	*offset += 2;

	*out = ((int16_t)p[0] << 8U) | (int16_t)p[1];
	return true;
}

bool tlv_read_i32_entry(const tlv_packet_t *pkt, size_t *offset, int32_t *out) {
	if (*offset + 4 > pkt->len) return false;
   
	const uint8_t *p = &pkt->val[*offset];
	*offset += 4;

	*out = ((int32_t)p[0] << 24UL) |
		   ((int32_t)p[1] << 16UL) |
		   ((int32_t)p[2] << 8UL)  |
		   (int32_t)p[3];

	return true;
}

bool tlv_read_i64_entry(const tlv_packet_t *pkt, size_t *offset, int64_t *out) {
	if (*offset + 8 > pkt->len) return false;
   
	const uint8_t *p = &pkt->val[*offset];
	*offset += 8;

	*out = ((int64_t)p[0] << 56ULL) |
		   ((int64_t)p[1] << 48ULL) |
		   ((int64_t)p[2] << 40ULL) |
		   ((int64_t)p[3] << 32ULL) |
		   ((int64_t)p[4] << 24ULL) |
		   ((int64_t)p[5] << 16ULL) |
		   ((int64_t)p[6] << 8ULL)  |
		   (int64_t)p[7];

	return true;
}

bool tlv_read_u8_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t *out) {
	if (*offset + 1 > pkt->len) return false;
	
	*out = (uint8_t)pkt->val[*offset];
	*offset += 1;

	return true;
}

bool tlv_read_u16_entry(const tlv_packet_t *pkt, size_t *offset, uint16_t *out) {
	if (*offset + 2 > pkt->len) return false;
	
	const uint8_t *p = &pkt->val[*offset];
	*offset += 2;

	*out = ((uint16_t)p[0] << 8U) | (uint16_t)p[1];
	return true;
}

bool tlv_read_u32_entry(const tlv_packet_t *pkt, size_t *offset, uint32_t *out) {
	if (*offset + 4 > pkt->len) return false;
   
	const uint8_t *p = &pkt->val[*offset];
	*offset += 4;

	*out = ((uint32_t)p[0] << 24UL) |
		   ((uint32_t)p[1] << 16UL) |
		   ((uint32_t)p[2] << 8UL)  |
		   (uint32_t)p[3];

	return true;
}

bool tlv_read_u64_entry(const tlv_packet_t *pkt, size_t *offset, uint64_t *out) {
	if (*offset + 8 > pkt->len) return false;
   
	const uint8_t *p = &pkt->val[*offset];
	*offset += 8;

	*out = ((uint64_t)p[0] << 56ULL) |
		   ((uint64_t)p[1] << 48ULL) |
		   ((uint64_t)p[2] << 40ULL) |
		   ((uint64_t)p[3] << 32ULL) |
		   ((uint64_t)p[4] << 24ULL) |
		   ((uint64_t)p[5] << 16ULL) |
		   ((uint64_t)p[6] << 8ULL)  |
		   (uint64_t)p[7];

	return true;
}

bool tlv_copy_str_entry(const tlv_packet_t *pkt, size_t *offset, char *dst, size_t dst_size) {
	if (dst == NULL || dst_size == 0) return false;
	if (*offset + 2 > pkt->len) return false;

	uint16_t str_len = ((uint16_t)pkt->val[*offset] << 8) | pkt->val[*offset + 1];
	*offset += 2;

	if (*offset + str_len > pkt->len) return false;

	size_t copy_len = (str_len < dst_size - 1) ? str_len : (dst_size - 1);
	memcpy(dst, &pkt->val[*offset], copy_len);
	dst[copy_len] = '\0';
	
	*offset += str_len;
	return true;
}

bool tlv_copy_mac_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t mac[6]) {
	if (*offset + 6 > pkt->len) return false;
	
	memcpy(mac, &pkt->val[*offset], 6);
	*offset += 6;

	return true;
}

bool tlv_copy_ip_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t ip[4]) {
	if (*offset + 4 > pkt->len) return false;
	
	memcpy(ip, &pkt->val[*offset], 4);
	*offset += 4;

	return true;
}

bool parse_timestamp(const tlv_packet_t *pkt, time_info_t *data) {
	size_t offset = 0;
	if (pkt->tag != TIMESYNC_TAG) return false;

	if (!tlv_read_i64_entry(pkt, &offset, &data->timestamp)) return false;

	return true;
}

bool parse_pc_info2(const tlv_packet_t *pkt, new_pc_info_t *data) {
	size_t offset = 0;
	if (pkt->tag != PCINFO_TAG) return false;

	if (!tlv_read_u8_entry(pkt, &offset, &data->count)) return false;

	for (uint8_t i = 0; i < data->count; i++) {
		uint8_t list_length = 0;

		if (!tlv_copy_str_entry(pkt, &offset, data->pc_info_entry[i].info_title, sizeof(data->pc_info_entry[i].info_title))) return false;
		if (!tlv_read_u8_entry(pkt, &offset, &list_length)) return false;

		data->pc_info_entry[i].count = list_length;

		for (uint8_t j = 0; j < list_length; j++) {
			if (!tlv_copy_str_entry(pkt, &offset, data->pc_info_entry[i].pc_info_key_val_entries[j].key, sizeof(data->pc_info_entry[i].pc_info_key_val_entries[j].key))) return false;
			if (!tlv_copy_str_entry(pkt, &offset, data->pc_info_entry[i].pc_info_key_val_entries[j].val, sizeof(data->pc_info_entry[i].pc_info_key_val_entries[j].val))) return false;
		}
	}

	return true;
}

bool parse_cpu_info(const tlv_packet_t *pkt, cpu_info_t *data) {
	if (pkt->tag != CPUINFO_TAG) return false;
	size_t offset = 0;
	uint8_t cpu_cores_safe = 0;

	if (!tlv_copy_str_entry(pkt, &offset, data->cpu_name, sizeof(data->cpu_name))) return false;
	if (!tlv_read_u8_entry(pkt, &offset, &data->total_usage)) return false;
	if (!tlv_read_u8_entry(pkt, &offset, &data->cores_count)) return false;

	// Если вдруг прилетит какой-нибудь 128-ядерный Threadripper
	cpu_cores_safe = data->cores_count;
	if (cpu_cores_safe > MAX_CPU_CORES) cpu_cores_safe = MAX_CPU_CORES;
	//offset += (data->cores_count - cpu_cores_safe);

	for (uint8_t i = 0; i < cpu_cores_safe; i++) {
		cpu_core_entry_t *cpu_core_entry = &data->cpu_core[i];
		if (!tlv_read_u8_entry(pkt, &offset, &cpu_core_entry->usage)) return false;
	}

	for (uint8_t i = 0; i < cpu_cores_safe; i++) {
		cpu_core_entry_t *cpu_core_entry = &data->cpu_core[i];
		if (!tlv_read_u16_entry(pkt, &offset, &cpu_core_entry->clock)) return false;
	}

	return true;
}

bool parse_ram_stats(const tlv_packet_t *pkt, ram_stats_t *data) {
	if (pkt->tag != RAM_STATS_TAG) return false;
	if (pkt->len < 24) return false;
	size_t offset = 0;

	if (!tlv_read_u64_entry(pkt, &offset, &data->total)) return false;
	if (!tlv_read_u64_entry(pkt, &offset, &data->free)) return false;
	if (!tlv_read_u64_entry(pkt, &offset, &data->avail)) return false;

	uint64_t used = (data->total >= data->avail) ? (data->total - data->avail) : 0;
	data->used = used;
	data->usage = (data->total > 0) ? (uint8_t)((used * 100) / data->total) : 0;

	return true;
}

bool parse_ram_info(const tlv_packet_t *pkt, ram_info_t *data) {
	if (pkt->tag != RAMDMI_TAG) return false;
	if (pkt->len < 11) return false;
	size_t offset = 0;
	uint8_t count = 0;

	while (offset + 11 <= pkt->len && count < MAX_RAM_MODULES) {
		ram_entry_t *ram_entry = &data->ram_module[count];
		
		if (!tlv_copy_str_entry(pkt, &offset, ram_entry->size, sizeof(ram_entry->size))) return false;
		if (!tlv_copy_str_entry(pkt, &offset, ram_entry->manufacturer, sizeof(ram_entry->manufacturer))) return false;
		if (!tlv_copy_str_entry(pkt, &offset, ram_entry->part_number, sizeof(ram_entry->part_number))) return false;
		if (!tlv_copy_str_entry(pkt, &offset, ram_entry->speed, sizeof(ram_entry->speed))) return false;
		if (!tlv_copy_str_entry(pkt, &offset, ram_entry->type, sizeof(ram_entry->type))) return false;

		count++;
	}

	data->count = count;
	return true;
}

bool parse_temp_info(const tlv_packet_t *pkt, temp_info_t *data) {
	if (pkt->tag != TEMPERATURE_TAG) return false;
	
	size_t offset = 0;
	uint8_t count = 0;

	while (offset < pkt->len && count < MAX_TEMP_SENSORS) {
		temp_sensor_entry_t *temp_sensor = &data->temp_sensor[count];
		
		if (!tlv_copy_str_entry(pkt, &offset, temp_sensor->sensor_name, sizeof(temp_sensor->sensor_name))) return false;
		if (!tlv_read_u8_entry(pkt, &offset, &temp_sensor->count)) return false; 
		if (temp_sensor->count > MAX_TEMP_SENSORS) return false; // Защита от переполнения

		for (uint8_t i = 0; i < temp_sensor->count; i++) {
			temp_sensor_values_entry_t *temp_values = &temp_sensor->sensor_values[i];
			if (!tlv_read_u32_entry(pkt, &offset, &temp_values->temp_input)) return false;
			if (!tlv_read_u32_entry(pkt, &offset, &temp_values->temp_max)) return false;
			if (!tlv_copy_str_entry(pkt, &offset, temp_values->temp_label, sizeof(temp_values->temp_label))) return false;

			uint8_t temp_value = 0;
			if (temp_values->temp_max > 0) {
				temp_value = (uint8_t)(((uint32_t)temp_values->temp_input * 100) / temp_values->temp_max);
			}
			temp_values->temp_value = temp_value;
		}

		count++;
	}

	if (offset != pkt->len) return false;

	data->count = count;
	return true;
}

bool parse_disks_info(const tlv_packet_t *pkt, disk_info_t *data) {
	if (pkt->tag != DISKS_TAG) return false;
	size_t offset = 0;
	uint8_t count = 0;

	while (offset + 31 <= pkt->len && count < MAX_DISKS) {
		disk_entry_t *disk_entry = &data->items[count];

		if (!tlv_read_u8_entry(pkt, &offset, &disk_entry->flags)) return false;
		disk_entry->is_rota_flag    = (disk_entry->flags & (1 << IS_ROTA)) != 0;
		disk_entry->is_hotplug_flag = (disk_entry->flags & (1 << IS_HOTPLUG)) != 0;

		if (!tlv_copy_str_entry(pkt, &offset, disk_entry->dev_name, sizeof(disk_entry->dev_name))) return false;
		if (!tlv_copy_str_entry(pkt, &offset, disk_entry->mnt, sizeof(disk_entry->mnt))) return false;
		if (!tlv_copy_str_entry(pkt, &offset, disk_entry->label, sizeof(disk_entry->label))) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &disk_entry->total)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &disk_entry->used)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &disk_entry->avail)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &disk_entry->r_rate)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &disk_entry->w_rate)) return false;

		uint64_t used = (disk_entry->total >= disk_entry->avail) ? (disk_entry->total - disk_entry->avail) : 0;
		disk_entry->usage = (disk_entry->total > 0) ? (uint8_t)((used * 100) / disk_entry->total) : 0;

		count++;
	}

	data->count = count;
	return true;
}

bool parse_net_info(const tlv_packet_t *pkt, net_info_t *data) {
	if (pkt->tag != NETWORK_TAG) return false;
	size_t offset = 0;
	uint8_t count = 0;

	while (offset + 32 <= pkt->len && count < MAX_NETWORK_DEV) {
		net_entry_t *net_entry = &data->net_dev[count];
		uint8_t net_dev_type = 0;

		if (!tlv_read_bool_entry(pkt, &offset, &net_entry->state)) return false;
		if (!tlv_read_u8_entry(pkt, &offset, &net_dev_type)) return false;
		if (!tlv_copy_str_entry(pkt, &offset, net_entry->ifname, sizeof(net_entry->ifname))) return false;
		if (!tlv_copy_mac_entry(pkt, &offset, net_entry->mac)) return false;
		if (!tlv_copy_ip_entry(pkt, &offset, net_entry->ipv4)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &net_entry->rx)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &net_entry->tx)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &net_entry->rx_speed)) return false;
		if (!tlv_read_u64_entry(pkt, &offset, &net_entry->tx_speed)) return false;
		if (!tlv_copy_str_entry(pkt, &offset, net_entry->wifi_info.ssid, sizeof(net_entry->wifi_info.ssid))) return false;
		if (!tlv_read_i8_entry(pkt, &offset, &net_entry->wifi_info.signal)) return false;

		net_entry->type = (net_dev_type_t)net_dev_type;

		count++;
	}

	data->count = count;
	return true;
}

size_t build_tlv_packet(uint8_t *buf, size_t out_size, uint8_t tag, const void *payload, uint16_t len) {
	size_t total_size = TLV_MIN_BYTES + len;

	if (buf == NULL || total_size > out_size) return 0;

	buf[0] = TLV_SYNC1;
	buf[1] = TLV_SYNC2;
	buf[2] = tag;
	buf[3] = (uint8_t)((len >> 8) & 0xFF);
	buf[4] = (len & 0xFF);

	if (payload != NULL && len > 0) {
		memcpy(&buf[5], payload, len);
	}

	uint8_t crc8 = calc_crc8_le(buf, total_size -1);
	buf[len + TLV_MIN_BYTES -1] = crc8;

	return total_size;
}

size_t usb_send_packet(uint8_t tag, const void *payload, uint16_t len) {
	uint8_t buf[64]; 
	size_t send_len = 0;

	send_len = build_tlv_packet(buf, sizeof(buf), tag, payload, len);

	if (send_len > 0) {
		int written = usb_serial_jtag_write_bytes(buf, send_len, pdMS_TO_TICKS(100));

		if (written < 0) {
			return 0;
		}

		return written;
	}

	return 0;
}