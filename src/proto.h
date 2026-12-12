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
#ifndef PTOTO_H_
#define PTOTO_H_

#include "globule.h"

#include <stdbool.h>
#include "esp_crc.h"
#include "esp_log.h"
#include "misc.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"

#define SYNC1_IDX    0
#define SYNC2_IDX    1
#define TAG_IDX      2
#define TAG_LEN_IDX1 3
#define TAG_LEN_IDX2 4
#define PAYLOAD_IDX  5

typedef struct {
	uint8_t tag;
	uint16_t len;
	const uint8_t *val;
	uint8_t crc8;
} tlv_packet_t;


/* Proto functions */
extern bool read_usb_data(uint8_t **rx_buffer, size_t **rx_position);
extern bool parse_tlv(uint8_t *buf, size_t *pos, tlv_packet_t *data);
extern bool tlv_next(uint8_t *buf, size_t *pos, const tlv_packet_t *data);

/* Copy functions */
extern bool tlv_read_bool_entry(const tlv_packet_t *pkt, size_t *offset, bool *out);
extern bool tlv_read_i8_entry(const tlv_packet_t *pkt, size_t *offset, int8_t *out);
extern bool tlv_read_i16_entry(const tlv_packet_t *pkt, size_t *offset, int16_t *out);
extern bool tlv_read_i32_entry(const tlv_packet_t *pkt, size_t *offset, int32_t *out);
extern bool tlv_read_i64_entry(const tlv_packet_t *pkt, size_t *offset, int64_t *out);
extern bool tlv_read_u8_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t *out);
extern bool tlv_read_u16_entry(const tlv_packet_t *pkt, size_t *offset, uint16_t *out);
extern bool tlv_read_u32_entry(const tlv_packet_t *pkt, size_t *offset, uint32_t *out);
extern bool tlv_read_u64_entry(const tlv_packet_t *pkt, size_t *offset, uint64_t *out);
extern bool tlv_copy_str_entry(const tlv_packet_t *pkt, size_t *offset, char *dst, size_t dst_size);
extern bool tlv_copy_mac_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t mac[6]);
extern bool tlv_copy_ip_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t ip[4]);

/* Parser functions*/
extern bool parse_timestamp(const tlv_packet_t *pkt, time_info_t *data);
extern bool parse_pc_info2(const tlv_packet_t *pkt, new_pc_info_t *data);
extern bool parse_cpu_info(const tlv_packet_t *pkt, cpu_info_t *data);
extern bool parse_ram_stats(const tlv_packet_t *pkt, ram_stats_t *data);
extern bool parse_ram_info(const tlv_packet_t *pkt, ram_info_t *data);
extern bool parse_temp_info(const tlv_packet_t *pkt, temp_info_t *data);
extern bool parse_disks_info(const tlv_packet_t *pkt, disk_info_t *data);
extern bool parse_net_info(const tlv_packet_t *pkt, net_info_t *data);

/* Sender functions */
extern size_t build_tlv_packet(uint8_t *buf, size_t out_size, uint8_t tag, const void *payload, uint16_t len);
extern size_t usb_send_packet(uint8_t tag, const void *payload, uint16_t len);

#endif /* PTOTO_H_ */