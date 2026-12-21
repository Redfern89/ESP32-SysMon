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
#include "main.h"
#include "esp_log.h"

void app_main() {
	init_usb_serial();
    lv_disp_t *disp = init_display();
    xpt2046_touch_init(disp);
	lv_obj_t *scr = lv_disp_get_scr_act(disp);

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
	static time_info_t time_info = {0};
	static new_pc_info_t new_pc_info = {0};
	static cpu_info_t cpu_info = {0};
	static ram_stats_t ram_stats = {0};
	static temp_info_t temp_info = {0};
	static disk_info_t disk_info = {0};
	static net_info_t net_info = {0};

	if (lvgl_port_lock(-1)) {
		
		lv_obj_set_style_bg_color(scr, UI_COL_BG, 0);
		lv_obj_set_scrollbar_mode(scr, LV_SCROLLBAR_MODE_OFF);
		lv_obj_set_scrollable(scr, false);
	
		ui_create_header(scr);
		ui_tabs_init(scr);
		ui_create_offline_tabs_content();
		
		ui_create_alert(scr, 350, 190, "Information", "Welcome to PC system monitor!", UI_ALERT_INFO);

    	lvgl_port_unlock();
	}

	while (1) {
		if (read_usb_data(&buf, &pos)) {

			if (lvgl_port_lock(-1)) {
				while(parse_tlv(buf, pos, &pkt)) {

					rx_last_time = esp_timer_get_time();
					if (!is_online) {
						is_online = true;
						ui_delete_alert();
						ui_tab_control_init();
						ui_main_init_tab();
					}

					if (parse_timestamp(&pkt, &time_info)) {
						set_esp32_rtc_time(time_info.timestamp);
					}

					if (parse_pc_info2(&pkt, &new_pc_info)) {
						if (rx_main_info_cnt != new_pc_info.count) {
							rx_main_info_cnt = new_pc_info.count;
							ui_sysinfo_init_tab(&new_pc_info);
						}
						ui_update_sysinfo(&new_pc_info);
					}
					
					if (parse_cpu_info(&pkt, &cpu_info)) {
						if (rx_cpu_cores != cpu_info.cores_count) {
							rx_cpu_cores = cpu_info.cores_count;
							ui_cpu_init_tab(&cpu_info);
						}
						ui_update_cpu(&cpu_info);
					}

					if (parse_ram_stats(&pkt, &ram_stats)) {
						if (!ram_stats_first_rx) {
							ram_stats_first_rx = true;
							ui_ram_init_tab();
						}
						ui_update_ram_stats(&ram_stats);
					}

					if (parse_temp_info(&pkt, &temp_info)) {
						if (rx_tmp_sensors != temp_info.count) {
							rx_tmp_sensors = temp_info.count;
							ui_temperature_init_tab(&temp_info);
						}
						ui_update_temperature(&temp_info);
					}

					if (parse_disks_info(&pkt, &disk_info)) {
						if (rx_disks_count != disk_info.count) {
							rx_disks_count = disk_info.count;
							ui_disks_init_tab(&disk_info);
						}
						ui_update_disks(&disk_info);
					}

					if (parse_net_info(&pkt, &net_info)) {
						if (rx_nets_count != net_info.count) {
							rx_nets_count = net_info.count;
							ui_networks_init_tab(&net_info);
						}
						ui_update_network_devices(&net_info);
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

				ui_create_alert(scr, 350, 140, "OFFLINE", "You are offline!", UI_ALERT_DANGER);

				lvgl_port_unlock();
			}
		}
		
	}
}