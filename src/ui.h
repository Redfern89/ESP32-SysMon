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
#ifndef UI_H_
#define UI_H_

#include "globule.h"
#include "hardware.h"
#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "misc.h"
#include "proto.h"
#include "esp_app_desc.h"

#define CYBERPUNK_THEME

/* Палитра цветов в кибер-панк стиле */
#ifdef CYBERPUNK_THEME
#define UI_COL_BG          lv_color_hex(0x0D1117)
#define UI_COL_ACCENT      lv_color_hex(0xFFFF23)
#define UI_COL_WARN_ACCENT lv_color_hex(0xFF0000)
#define UI_COL_TEXT_MAIN   lv_color_hex(0xF0F6FC)
#define UI_COL_TEXT_MUTED  lv_color_hex(0x8B949E)
#define UI_COL_TEXT_DARK   lv_color_hex(0x050814)
#define UI_COL_CARD_BG     lv_color_hex(0x161b22)
#define UI_COL_CARD_BORDER lv_color_hex(0xc7c6c5)

/* Альтернативный цвет. Тоже прикольный. Оставлю пока сдесь */
#ifndef UI_COL_ACCENT
#define UI_COL_ACCENT      lv_color_hex(0x28FF52)
#endif

#endif

#ifdef MATERIAL_THEME
/* Палитра цветов (Бело-синяя светлая тема) */
#define UI_COL_BG          lv_color_hex(0xF4F7FA) // Светлый холодный серо-голубой фон
#define UI_COL_ACCENT      lv_color_hex(0x0066FF) // Яркий, насыщенный синий акцент
#define UI_COL_WARN_ACCENT lv_color_hex(0xE53935) // Смягченный красный (не режет глаз на белом)
#define UI_COL_TEXT_MAIN   lv_color_hex(0x111827) // Глубокий темно-синий/графитовый (вместо резкого черного)
#define UI_COL_TEXT_MUTED  lv_color_hex(0x64748B) // Приглушенный серо-синий для подписей
#define UI_COL_TEXT_DARK   lv_color_hex(0xFFFFFF) // Инвертированный белый текст (для синих кнопок)
#define UI_COL_CARD_BG     lv_color_hex(0xFFFFFF) // Чисто белые карточки (отлично читаются на фоне BG)
#define UI_COL_CARD_BORDER lv_color_hex(0xCBD5E1) // Мягкая серо-голубая обводка карточек
#endif

#define TABS_SKEW_PX  25
#define TAB_MAIN      0
#define TAB_SYS_INFO  1
#define TAB_CPU       2
#define TAB_RAM       3
#define TAB_SENSORS   4
#define TAB_DISKS     5
#define TAB_NETWORK   6
#define TAB_CONTROL   7
#define TAB_ABOUT     8
#define DEFAULT_TAB   TAB_MAIN

LV_IMAGE_DECLARE(cpu64);
LV_IMAGE_DECLARE(chip64);
LV_IMAGE_DECLARE(temp32);
LV_IMAGE_DECLARE(temp64);
LV_IMAGE_DECLARE(hdd64);
LV_IMAGE_DECLARE(ssd64);
LV_IMAGE_DECLARE(mmc64);
LV_IMAGE_DECLARE(nvme64);
LV_IMAGE_DECLARE(hotplug64);
LV_IMAGE_DECLARE(loop64);
LV_IMAGE_DECLARE(eth64);
LV_IMAGE_DECLARE(tunnel64);
LV_IMAGE_DECLARE(wifi64_10);
LV_IMAGE_DECLARE(wifi64_50);
LV_IMAGE_DECLARE(wifi64_80);
LV_IMAGE_DECLARE(wifi64_100);

LV_FONT_DECLARE(monospacereg_14);
LV_FONT_DECLARE(monospacereg_16);

typedef enum {
	UI_ALERT_INFO,
	UI_ALERT_DANGER
} ui_alert_type_t;

typedef struct {
	const char *text;
	int32_t w;
	int32_t h;
	bool active;
	lv_obj_t *btn;
	lv_obj_t *lbl;
	lv_obj_t *container;
} tab_btn_t;

typedef struct {
	lv_obj_t *header_obj;
	lv_obj_t *header_lbl;
	lv_obj_t *status_lbl;
	lv_obj_t *status_dot;
	lv_obj_t *tabs_tileview;
	lv_obj_t *alert;
	tab_btn_t tabs[10];
} ui_global_t;

//typedef struct {
//	lv_obj_t *card;
//	lv_obj_t *arc;
//	lv_obj_t *perc_lbl;
//	lv_obj_t *title_lbl;
//	lv_obj_t *icon;
//} ui_dashboard_metric_card_t;
//
//typedef struct {
//	lv_obj_t *card;
//	lv_obj_t *sensor_lbl;
//	lv_obj_t *icon;
//	lv_obj_t *bar;
//	lv_obj_t *val_lbl;
//} ui_dashboard_temp_card_t;
//
//typedef struct {
//	lv_obj_t *card;
//	lv_obj_t *title_lbl;
//	lv_obj_t *val_lbl;
//	lv_obj_t *led;
//} ui_dashboard_simple_card;
//
//typedef struct {
//	ui_dashboard_metric_card_t metric_cards[2];
//	ui_dashboard_temp_card_t temp_card;
//	ui_dashboard_simple_card simple_cards[2];
//} ui_dashboard_new_t;

typedef struct {
	lv_obj_t *cpu_icon;
    lv_obj_t *cpu_arc;
    lv_obj_t *cpu_lbl;
    lv_obj_t *ram_arc;
	lv_obj_t *ram_icon;
    lv_obj_t *ram_lbl;
	lv_obj_t *temp_label;
    lv_obj_t *temp_bar;
    lv_obj_t *temp_lbl;
    lv_obj_t *uptime_lbl;
    lv_obj_t *net_led;
    lv_obj_t *net_lbl;
	char last_temp_sensor[24];
} ui_dashboard_t;

typedef struct {
	lv_obj_t *key_lbl;
	lv_obj_t *val_lbl;
} ui_main_info_key_val_entry_t;

typedef struct {
	lv_obj_t *info_card_obj;
	lv_obj_t *info_title_lbl;
	ui_main_info_key_val_entry_t key_val_entries[10];
	uint8_t count;
} ui_main_info_entry_t;

typedef struct {
	lv_obj_t *container;
	ui_main_info_entry_t info_entries[10];
	uint8_t count;
} ui_main_info_t;

typedef struct {
	lv_obj_t *core_load_bar;
	lv_obj_t *core_load_lbl;
	lv_obj_t *core_clock_lbl;
} ui_cpu_core_entry_t;

typedef struct {
	const char *cpu_name;
	uint8_t cores_count;
	lv_obj_t *cores_load_grid;
	lv_obj_t *cpu_utilization_lbl;
	lv_obj_t *cpu_chart;
	lv_chart_series_t *cpu_ser;
	ui_cpu_core_entry_t cpu_cores[MAX_CPU_CORES];
} ui_cpu_t;

typedef struct {
	lv_obj_t *ram_stats_container;
	lv_obj_t *lbl_used;
	lv_obj_t *lbl_free;
	lv_obj_t *lbl_avail;
	lv_obj_t *ram_bar;
	lv_obj_t *ram_chart;
	lv_chart_series_t *ram_ser;
	lv_obj_t *ram_utilization_lbl;
} ui_ram_t;

typedef struct {
	lv_obj_t *sensor_name_lbl;
	lv_obj_t *temp_bar;
	lv_obj_t *temp_value_lbl;
} ui_temp_values_entry_t;

typedef struct {
	lv_obj_t *temp_entry;
	lv_obj_t *sensor_name;
	lv_obj_t *sensor_icon;
	ui_temp_values_entry_t temp_values[MAX_TEMP_SENSORS];
} ui_temp_entry_t;

typedef struct {
	uint8_t sensors_count;
	ui_temp_entry_t temp_entries[MAX_TEMP_SENSORS];
} ui_temp_t;


typedef struct {
	lv_obj_t *disk_card_obj;
	lv_obj_t *disk_name_lbl;
	lv_obj_t *disk_label_lbl;
	lv_obj_t *disk_mnt_lbl;
	lv_obj_t *disk_usage_lbl_perc;
	lv_obj_t *disk_size_lbl;
	lv_obj_t *disk_usage_bar;
	lv_obj_t *disk_rw_lbl;
	lv_obj_t *disk_icon;
} ui_disk_entry_t;

typedef struct {
	ui_disk_entry_t disks[MAX_DISKS];
	uint8_t count;
} ui_disk_t;

typedef struct {
	lv_obj_t *network_card_obj;
	lv_obj_t *icon;
	lv_obj_t *ifname_lbl;
	lv_obj_t *status_dot;
	lv_obj_t *ip_lbl;
	lv_obj_t *mac_lbl;
	lv_obj_t *stat_lbl;
	lv_obj_t *speed_lbl;
	lv_obj_t *ssid_lbl;
} ui_network_entry_t;

typedef struct {
	ui_network_entry_t entries[MAX_NETWORK_DEV];
	uint8_t count;
} ui_network_t;


// ==========================================
// Общий UI, шапка, вкладки и статус связи
// ==========================================
extern void ui_create_alert(lv_obj_t *parent, int16_t w, int16_t h, const char *title, const char *text, ui_alert_type_t type);
extern void ui_delete_alert(void);
extern void ui_create_header(lv_obj_t *parent);
extern void ui_tabs_init(lv_obj_t *parent);
extern void ui_tab_control_init(void);
extern void ui_create_offline_tabs_content(void);

extern void ui_update_user_host(const char *user, const char *host);
extern void ui_set_offline(void);
extern void ui_set_online(const char *port);

// ==========================================
// Основная вкладка / Main
// ==========================================
extern void ui_main_init_tab(void);

// ==========================================
// Основная информация (Ssytem Info / PC Info)
// ==========================================
extern void ui_sysinfo_init_tab(const new_pc_info_t *new_pc_info);
extern void ui_create_sysinfo_cards(uint8_t count);
extern void ui_create_sysinfo_key_vals(uint8_t entry, uint8_t count);
extern void ui_update_sysinfo_tile(uint8_t entry, const char *title);
extern void ui_update_sysinfo_key_val(uint8_t entry, uint8_t row, const char *key, const char *val);
extern void ui_update_sysinfo(const new_pc_info_t *pc_info);

// ==========================================
// Процессор (CPU)
// ==========================================
extern void ui_cpu_init_tab(const cpu_info_t *cpu_info);
extern void ui_create_cpu_chart(lv_obj_t *parent, const char *cpu_name);
extern void ui_create_cpu_cores_grid(lv_obj_t *parent, uint8_t count);
extern void ui_clean_cpu_cores(void);
extern void ui_update_cpu_usage(uint8_t total_usage);
extern void ui_update_cpu_cores_usage(uint8_t core, uint8_t usage, uint16_t clock);
extern void ui_update_cpu(const cpu_info_t *cpu_info);

// ==========================================
// Оперативная память (RAM)
// ==========================================
extern void ui_ram_init_tab(void);
extern void ui_create_ram_stats(lv_obj_t *parent);
extern void ui_create_ram_chart(lv_obj_t *parent);
extern void ui_update_ram_stats(const ram_stats_t *ram_stats);

// ==========================================
// Температура (Temperature)
// ==========================================
extern void ui_temperature_init_tab(const temp_info_t *temp_info);
extern void ui_create_temperature_entries(uint8_t count);
extern void ui_create_temperature_values_entries(uint8_t entry, uint8_t count);
extern void ui_update_temperature_entry(uint8_t entry, const char *name);
extern void ui_update_temperature_entry_values(uint8_t entry, uint8_t val_entry, uint32_t temp_max, uint32_t temp_input, uint8_t temp_value, const char *temp_label);
extern void ui_update_temperature(const temp_info_t *temp_info);

// ==========================================
// Диски / Накопители (Disks)
// ==========================================
extern void ui_disks_init_tab(const disk_info_t *disk_info);
extern void ui_create_disks_entries(uint8_t disks_count);
extern void ui_update_disk_entry(uint8_t entry, const char *name, const char *label, const char *mnt, uint64_t total, uint64_t avail, uint64_t used, uint64_t r_rate, uint64_t w_rate, uint8_t usage, uint8_t rota_flag, uint8_t hotplug_flag);
extern void ui_update_disks(disk_info_t *disk_info);

// ==========================================
// Сеть (Networks)
// ==========================================
extern void ui_networks_init_tab(const net_info_t *net_info);
extern void ui_create_networks_entries(uint8_t net_devices_count);
extern void ui_update_network_entry(uint8_t entry, bool state, net_dev_type_t type, const char *ifname, const uint8_t mac[6], const uint8_t ipv4[4], uint64_t rx, uint64_t tx, uint64_t rx_speed, uint64_t tx_speed, const char *ssid, int8_t signal);
extern void ui_update_network_devices(const net_info_t *net_info);

// ==========================================
// коротко о ... (About)
// ==========================================
extern void ui_about_init_tab(void);

#endif /* UI_H_ */