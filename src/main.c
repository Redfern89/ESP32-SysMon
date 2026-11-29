#include "main.h"

void app_main() {
	uint8_t *buf = NULL;
	size_t *pos = NULL;
	uint8_t rx_cpu_cores = 0;
	uint8_t rx_disks_count = 0;
	uint8_t rx_net_count = 0;
	uint8_t rx_ram_modules = 0;
	bool is_online = false;
	int64_t rx_last_time = 0;
	char temp_result[STR_LENGTH];
	static tlv_packet_t pkt = {0};
	static pc_info_t pc_info = {0};
	static cpu_info_t cpu_info = {0};
	static ram_stats_t ram_stats = {0};
	static disk_info_t disk_info = {0};
	static temp_info_t temp_info = {0};
	static net_info_t net_info = {0};
	static ram_info_t ram_info = {0};

	init_usb_serial();
    lv_disp_t *disp = init_display();
    xpt2046_touch_init(disp);

	if (lvgl_port_lock(0)) {
		init_ui(disp);
    	lvgl_port_unlock();
	}
	
	while (1) {
		if (read_usb_data(&buf, &pos)) {
			lvgl_port_lock(0);
			while(parse_tlv(buf, pos, &pkt)) {

				rx_last_time = esp_timer_get_time();
				if (!is_online) {
					is_online = true;
					ui_update_online(true);
				}

				if (parse_pc_info(&pkt, &pc_info)) {
					ui_update_header(pc_info.whoami, pc_info.hostname);
				}
				if (parse_cpu_info(&pkt, &cpu_info)) {
					if (rx_cpu_cores != cpu_info.cores_count) {
						rx_cpu_cores = cpu_info.cores_count;
						ui_clean_cpu_cores_grid();
						ui_create_cpu_cores_grid(rx_cpu_cores);
					}
					for (uint8_t i = 0; i < cpu_info.cores_count; i++) {
						ui_update_cpu_core_usage(i, cpu_info.cpu_core[i].usage, cpu_info.cpu_core[i].clock);
					}
					ui_update_cpu_name(cpu_info.cpu_name);
					ui_update_cpu_usage(cpu_info.total_usage);
				}
				if (parse_ram_stats(&pkt, &ram_stats)) {
					ui_update_ram_stats(ram_stats.total, ram_stats.free, ram_stats.avail, ram_stats.usage);
				}
				if (parse_temp_info(&pkt, &temp_info)) {
					size_t temp_offset = 0;
					for (uint8_t i = 0; i < temp_info.count; i++) {
						temp_entry_t *s = &temp_info.temp_sensor[i];

						if (i > 0 && temp_offset < sizeof(temp_result)) {
							temp_offset += snprintf(temp_result + temp_offset, sizeof(temp_result) - temp_offset, " | ");
						}

						if (temp_offset < sizeof(temp_result)) {
							temp_offset += snprintf(temp_result + temp_offset, sizeof(temp_result) - temp_offset, 
											"%s: %.1f°C", s->sensor_name, s->temp / 1000.0F);
						}
					}
					if (temp_info.count == 0) {
						temp_result[0] = '\0';
					}

					ui_update_temp_val(temp_result);
				}
				if (parse_disks_info(&pkt, &disk_info)) {
					if (rx_disks_count != disk_info.count) {
						rx_disks_count = disk_info.count;
						ui_disks_cards_clean();
						ui_create_disk_cards(rx_disks_count);
					}

					for (uint8_t i = 0; i < disk_info.count; i++) {
						ui_update_disk_card(i, 
							disk_info.items[i].dev_name,
							disk_info.items[i].label,
							disk_info.items[i].mnt,
							disk_info.items[i].total,
							disk_info.items[i].avail,
							disk_info.items[i].used,
							disk_info.items[i].usage,
							disk_info.items[i].is_rota_flag,
							disk_info.items[i].is_hotplug_flag
						);
					}
				}
				
				if (parse_net_info(&pkt, &net_info)) {
					if (rx_net_count != net_info.count) {
						rx_net_count = net_info.count;
						ui_net_cards_clean();
						ui_create_net_cards(rx_net_count);
					}
					for (uint8_t i = 0; i < net_info.count; i++) {
						ui_update_net_card(i,
							net_info.net_dev[i].type,
							net_info.net_dev[i].ifname,
							net_info.net_dev[i].mac,
							net_info.net_dev[i].ipv4,
							net_info.net_dev[i].rx,
							net_info.net_dev[i].tx,
							net_info.net_dev[i].ssid,
							net_info.net_dev[i].signal
						);
					}
				}

				if (parse_ram_info(&pkt, &ram_info)) {
					if (rx_ram_modules != ram_info.count) {
						rx_ram_modules = ram_info.count;
						ui_ram_cards_clean();
						ui_create_ram_cards(rx_ram_modules);
					}

					for (uint8_t i = 0; i < ram_info.count; i++) {
						ui_update_ram_info_card(i,
								ram_info.ram_module[i].size,
								ram_info.ram_module[i].type,
								ram_info.ram_module[i].manufacturer,
								ram_info.ram_module[i].speed,
								ram_info.ram_module[i].part_number
						);
					}
				}

				tlv_next(buf, pos, &pkt);
			}
			lvgl_port_unlock();
		}

		if (is_online && (esp_timer_get_time() - rx_last_time > RX_TIMEOUT)) {
			is_online = false;
			rx_cpu_cores = 0;
			rx_disks_count = 0;
			rx_net_count = 0;
			rx_ram_modules = 0;

			lvgl_port_lock(0);
			ui_update_online(false);
			lvgl_port_unlock();
		}
	}
}