#ifndef UI_H_
#define UI_H_

#include "globule.h"
#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "misc.h"

// Палитра цветов
#define COL_BLACK        lv_color_hex(0x000000)
#define COL_BG           lv_color_hex(0x0D1117)
#define COL_CARD         lv_color_hex(0x161B22)
#define COL_BORDER       lv_color_hex(0x30363D)
#define COL_TEXT_RED     lv_color_hex(0xFF0000)
#define COL_TEXT_GREEN   lv_color_hex(0x00FF00)
#define COL_TEXT_MAIN    lv_color_hex(0xF0F6FC)
#define COL_TEXT_MUTED   lv_color_hex(0x8B949E)
#define COL_CPU_ACCENT   lv_color_hex(0xfffb2b)
#define COL_RAM_ACCENT   lv_color_hex(0xfffb2b)
#define COL_DOT_ONLINE   lv_color_hex(0x00ff00)
#define COL_WARN_ACCENT  lv_color_hex(0xF85149)
#define COL_TEMP         lv_color_hex(0x00FF00)

/* Init functions */
extern lv_obj_t *create_scr(lv_disp_t *disp);
extern void init_ui(lv_disp_t *disp);

/* Create functions */
extern void ui_create_cpu_cores_grid(uint8_t count);
extern void ui_create_ram_cards(uint8_t ram_cards_count);
extern void ui_create_disk_cards(uint8_t labels_count);
extern void ui_create_net_cards(uint8_t count);

/* Update functions */
extern void ui_update_header(const char *whoami, const char *hostname);
extern void ui_update_online(bool is_online);
extern void ui_update_cpu_name(const char *cpu_name);
extern void ui_update_cpu_usage(int value);
extern void ui_update_ram_usage(int value);
extern void ui_update_ram_stats(uint64_t total, uint64_t free, uint64_t avail, uint8_t usage);
extern void ui_update_temp_val(const char *value);
extern void ui_update_cpu_core_usage(uint8_t cpu_core, uint8_t cpu_core_load, uint16_t clock);
extern void ui_update_disk_card(uint8_t lbl, const char *name, const char *label, const char *mnt, uint64_t total, uint64_t avail, uint64_t used, uint8_t usage, uint8_t rota_flag, uint8_t hotplug_flag);
extern void ui_update_net_card(uint8_t card, uint8_t type, const char *ifname, const uint8_t mac[6], const uint8_t ipv4[4], uint64_t rx, uint64_t tx, const char *ssid, uint8_t signal);
extern void ui_update_ram_info_card(uint8_t card, const char* size, const char *type, const char *manufac, const char *speed, const char *part);

/* Clean functions */
extern void ui_clean_cpu_cores_grid(void);
extern void ui_disks_cards_clean(void);
extern void ui_net_cards_clean(void);
extern void ui_ram_cards_clean(void);

LV_IMAGE_DECLARE(cpu64);
LV_IMAGE_DECLARE(chip64);
LV_IMAGE_DECLARE(temp32);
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


#endif /* UI_H_ */