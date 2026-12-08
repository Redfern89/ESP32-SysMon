#include "main.h"
#include "esp_log.h"


void app_main() {
	init_usb_serial();
    lv_disp_t *disp = init_display();
    xpt2046_touch_init(disp);

	uint8_t *buf = NULL;
	size_t *pos = NULL;
	bool is_online = false;
	bool ram_stats_first_rx = 0;
	int64_t rx_last_time = 0;
	uint8_t rx_main_info_cnt = 0;
	uint8_t rx_cpu_cores = 0;
	uint8_t rx_tmp_sensors = 0;
	uint8_t rx_disks_count = 0;
	uint8_t rx_nets_count = 0;

	static tlv_packet_t pkt = {0};
	//static pc_info_t pc_info = {0};
	static new_pc_info_t new_pc_info = {0};
	static cpu_info_t cpu_info = {0};
	static ram_stats_t ram_stats = {0};
	static temp_info_t temp_info = {0};
	static disk_info_t disk_info = {0};
	static net_info_t net_info = {0};

	char bytes_h[16];

	if (lvgl_port_lock(-1)) {
		lv_obj_t *scr = lv_disp_get_scr_act(disp);
		lv_obj_set_style_bg_color(scr, UI_COL_BG, 0);
		lv_obj_set_scrollbar_mode(scr, LV_SCROLLBAR_MODE_OFF);
		lv_obj_set_scrollable(scr, false);
	
		ui_create_header(scr);
		ui_tabs_init(scr);
		ui_create_offline_tabs_content();
		
    	lvgl_port_unlock();
	}

	while (1) {
		if (read_usb_data(&buf, &pos)) {

			if (lvgl_port_lock(-1)) {
				while(parse_tlv(buf, pos, &pkt)) {

					rx_last_time = esp_timer_get_time();
					if (!is_online) {
						is_online = true;
						ui_tab_control_init();
					}

					if (parse_pc_info2(&pkt, &new_pc_info)) {
						if (rx_main_info_cnt != new_pc_info.count) {
							rx_main_info_cnt = new_pc_info.count;
							ui_tab_main_info_init(new_pc_info.count);
							for (uint8_t i = 0; i < new_pc_info.count; i++) {
								ui_create_main_info_key_vals(i, new_pc_info.pc_info_entry[i].count);
							}
						}

						for (uint8_t i = 0; i < new_pc_info.count; i++) {
							ui_update_main_info_tile(i, new_pc_info.pc_info_entry[i].info_title);
							for (uint8_t j = 0; j < new_pc_info.pc_info_entry[i].count; j++) {
								if (strcmp(new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].key, "PORT") == 0) {
									ui_set_online(new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].val);
								}
								if (
									(strcmp(new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].key, "RX") == 0) || 
									(strcmp(new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].key, "TX") == 0) ||
									(strcmp(new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].key, "RAM") == 0)) 
								{
									/* Тут живем в страхе, что не прилетит мусор */
									uint64_t bytes = strtoull(new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].val, NULL, 10);
									format_bytes(bytes, bytes_h, sizeof(bytes_h));
									ui_update_main_info_key_val(i, j, 
											new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].key,
											bytes_h
									);
								} else {
									ui_update_main_info_key_val(i, j, 
											new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].key,
											new_pc_info.pc_info_entry[i].pc_info_key_val_entries[j].val
									);
								}
							}
						}
					}
					
					if (parse_cpu_info(&pkt, &cpu_info)) {
						if (rx_cpu_cores != cpu_info.cores_count) {
							rx_cpu_cores = cpu_info.cores_count;
							ui_tab_cpu_init(cpu_info.cpu_name, cpu_info.cores_count);
						}

						ui_update_cpu_usage(cpu_info.total_usage);
						for (uint8_t i = 0; i < cpu_info.cores_count; i++) {
							ui_update_cpu_cores_usage(i, cpu_info.cpu_core[i].usage, cpu_info.cpu_core[i].clock);
						}
					}

					if (parse_ram_stats(&pkt, &ram_stats)) {
						if (!ram_stats_first_rx) {
							ram_stats_first_rx = true;
							ui_tab_ram_init();
						}
						ui_update_ram_stats(ram_stats.total, ram_stats.free, ram_stats.avail, ram_stats.usage);
					}

					if (parse_temp_info(&pkt, &temp_info)) {
						if (rx_tmp_sensors != temp_info.count) {
							rx_tmp_sensors = temp_info.count;
							ui_create_temperature_entries(temp_info.count);

							for (uint8_t i = 0; i < temp_info.count; i++) {
								ui_create_temperature_values_entries(i, temp_info.temp_sensor[i].count);
							}
						}

						for (uint8_t i = 0; i < temp_info.count; i++) {
							ui_update_temperature_entry(i, temp_info.temp_sensor[i].sensor_name);
							for (uint8_t j = 0; j < temp_info.temp_sensor[i].count; j++) {
								ui_update_temperature_entry_values(i, j, 
										temp_info.temp_sensor[i].sensor_values[j].temp_max,
										temp_info.temp_sensor[i].sensor_values[j].temp_input,
										temp_info.temp_sensor[i].sensor_values[j].temp_value,
										temp_info.temp_sensor[i].sensor_values[j].temp_label
								);
							}
						}
					}

					if (parse_disks_info(&pkt, &disk_info)) {
						if (rx_disks_count != disk_info.count) {
							rx_disks_count = disk_info.count;
							ui_create_disks_entries(disk_info.count);
						}
					

						for (uint8_t i = 0; i < disk_info.count; i++) {
							ui_update_disk_entry(i, 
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
						if (rx_nets_count != net_info.count) {
							rx_nets_count = net_info.count;
							ui_create_networks_entries(net_info.count);
						}
						for (uint8_t i = 0; i < net_info.count; i++) {
							ui_update_network_entry(i,
									net_info.net_dev[i].state,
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

					tlv_next(buf, pos, &pkt);
				}
				lvgl_port_unlock();
			}
		}

		if (is_online && (esp_timer_get_time() - rx_last_time > RX_TIMEOUT)) {
			is_online = false;
			rx_main_info_cnt = 0;
			rx_cpu_cores = 0;
			ram_stats_first_rx = false;
			rx_tmp_sensors = 0;
			rx_disks_count = 0;
			rx_nets_count = 0;

			if (lvgl_port_lock(-1)) {
				ui_set_offline();
				ui_clean_cpu_cores();
				ui_create_offline_tabs_content();
				lvgl_port_unlock();
			}
		}
		
	}
}