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

//static void close_alert_cb(lv_event_t * e) {
//    lv_obj_t * alert = (lv_obj_t *)lv_event_get_user_data(e);
//    if (alert != NULL) {
//        lv_obj_delete(alert); // В LVGL v8 используй lv_obj_del(alert);
//    }
//}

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
	static new_pc_info_t new_pc_info = {0};
	static cpu_info_t cpu_info = {0};
	static ram_stats_t ram_stats = {0};
	static temp_info_t temp_info = {0};
	static disk_info_t disk_info = {0};
	static net_info_t net_info = {0};

	if (lvgl_port_lock(-1)) {
		lv_obj_t *scr = lv_disp_get_scr_act(disp);
		lv_obj_set_style_bg_color(scr, UI_COL_BG, 0);
		lv_obj_set_scrollbar_mode(scr, LV_SCROLLBAR_MODE_OFF);
		lv_obj_set_scrollable(scr, false);
	
		ui_create_header(scr);
		ui_tabs_init(scr);
		ui_create_offline_tabs_content();
		
		/*lv_obj_t *alert = lv_obj_create(scr);
		lv_obj_set_style_bg_color(alert, UI_COL_CARD_BG, 0);
		lv_obj_set_style_border_color(alert, UI_COL_ACCENT, 0);
		lv_obj_set_style_border_width(alert, 1, 0);
		lv_obj_set_style_radius(alert, 5, 0);
		lv_obj_set_scrollbar_mode(alert, LV_SCROLLBAR_MODE_OFF);
		lv_obj_set_scrollable(alert, false);
		lv_obj_set_size(alert, 320, 140);
		lv_obj_center(alert);

		lv_obj_t *close_btn = lv_button_create(alert);
		lv_obj_align(close_btn, LV_ALIGN_BOTTOM_LEFT, 5, 5);
		lv_obj_set_style_radius(close_btn, 5, 0);
		lv_obj_set_style_bg_color(close_btn, UI_COL_CARD_BG, LV_STATE_DEFAULT);
		lv_obj_set_style_bg_opa(close_btn, LV_OPA_COVER, LV_STATE_DEFAULT);
		lv_obj_set_style_border_color(close_btn, UI_COL_ACCENT, LV_STATE_DEFAULT);
		lv_obj_set_style_border_width(close_btn, 2, LV_STATE_DEFAULT);
		lv_obj_set_style_bg_opa(close_btn, LV_OPA_COVER, LV_STATE_PRESSED);
		lv_obj_add_event_cb(close_btn, close_alert_cb, LV_EVENT_CLICKED, alert);

		lv_obj_t *close_lbl = lv_label_create(close_btn);
		lv_label_set_text(close_lbl, "CLOSE");
		lv_obj_set_style_text_color(close_lbl, UI_COL_ACCENT, 0);
		lv_obj_set_style_text_font(close_lbl, &lv_font_montserrat_18, 0);
		lv_obj_center(close_lbl);*/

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
							ui_main_info_init_tab(&new_pc_info);
						}
						ui_update_pc_info(&new_pc_info);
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
						ui_update_disk(&disk_info);
					}

					if (parse_net_info(&pkt, &net_info)) {
						if (rx_nets_count != net_info.count) {
							rx_nets_count = net_info.count;
							ui_networks_init_tab(&net_info);
						}
						ui_update_network(&net_info);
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