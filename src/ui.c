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
#include "ui.h"

static tab_btn_t tabs[] = {
    { .text = LV_SYMBOL_BARS     " DASHBOARD",       .w = 180,  .h = 35, .active = true  },
    { .text = LV_SYMBOL_LIST     " SYSTEM INFO",     .w = 180,  .h = 35, .active = false },
    { .text = LV_SYMBOL_CHARGE   " CPU",             .w = 110,  .h = 35, .active = false },
    { .text = LV_SYMBOL_SD_CARD  " RAM",             .w = 110,  .h = 35, .active = false },
    { .text = LV_SYMBOL_TINT     " TEMPERATURE",     .w = 195,  .h = 35, .active = false },
    { .text = LV_SYMBOL_DRIVE    " DISKS",           .w = 120,  .h = 35, .active = false },
    { .text = LV_SYMBOL_WIFI     " NETWORK",         .w = 160,  .h = 35, .active = false },
    { .text = LV_SYMBOL_NEW_LINE " CONTROL",         .w = 160,  .h = 35, .active = false },
    { .text = LV_SYMBOL_HOME     " ABOUT",           .w = 140,  .h = 35, .active = false }
};
#define TABS_COUNT (sizeof(tabs) / sizeof(tabs[0]))

static ui_global_t ui_global;
static ui_dashboard_t ui_dashboard;
static ui_main_info_t ui_main_info;
static ui_cpu_t ui_cpu;
static ui_ram_t ui_ram;
static ui_temp_t ui_temp;
static ui_disk_t ui_disk;
static ui_network_t ui_network;

static void close_alert_cb(lv_event_t * e) {
    lv_obj_t * alert = (lv_obj_t *)lv_event_get_user_data(e);
    if (alert != NULL) {
        lv_obj_delete(alert);
    }
}

void ui_create_alert(lv_obj_t *parent, int16_t w, int16_t h, const char *title, const char *text, ui_alert_type_t type) {
    lv_obj_t *alert = lv_obj_create(parent);
    lv_obj_set_style_pad_all(alert, 0, 0);
    lv_obj_set_style_bg_color(alert, UI_COL_CARD_BG, 0);
    lv_obj_set_style_border_width(alert, 2, 0);
    lv_obj_set_style_radius(alert, 5, 0);
    lv_obj_set_scrollbar_mode(alert, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollable(alert, false);
    lv_obj_set_size(alert, w, h);
    lv_obj_center(alert);

    lv_obj_t *alert_title = lv_obj_create(alert);
    lv_obj_set_style_pad_all(alert_title, 0, 0);
    lv_obj_set_style_radius(alert_title, 0, 0);
    lv_obj_set_scrollbar_mode(alert_title, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollable(alert_title, false);
    lv_obj_set_size(alert_title, w, 40);
    lv_obj_align(alert_title, LV_ALIGN_TOP_LEFT, 0, 0);

    lv_obj_t *alert_title_lbl = lv_label_create(alert_title);
    lv_label_set_text(alert_title_lbl, title ? title : "");
    lv_obj_set_style_text_color(alert_title_lbl, UI_COL_TEXT_DARK, 0);
    lv_obj_set_style_text_font(alert_title_lbl, &lv_font_montserrat_16, 0);
    lv_obj_align(alert_title_lbl, LV_ALIGN_LEFT_MID, 10, 0);

    lv_obj_t *alert_text_lbl = lv_label_create(alert);
    lv_label_set_long_mode(alert_text_lbl, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(alert_text_lbl, w - 24);
    lv_label_set_text(alert_text_lbl, text ? text : "");
    lv_obj_set_style_text_color(alert_text_lbl, UI_COL_TEXT_MAIN, 0);
    lv_obj_set_style_text_font(alert_text_lbl, &lv_font_montserrat_16, 0);
    lv_obj_align(alert_text_lbl, LV_ALIGN_TOP_LEFT, 12, 52);

    lv_obj_t *close_btn = lv_button_create(alert);
    lv_obj_align(close_btn, LV_ALIGN_BOTTOM_RIGHT, -10, -10);
    lv_obj_set_style_radius(close_btn, 5, 0);
    lv_obj_set_style_bg_color(close_btn, UI_COL_CARD_BG, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(close_btn, LV_OPA_COVER, LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(close_btn, 2, 0);
    lv_obj_set_style_bg_opa(close_btn, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_add_event_cb(close_btn, close_alert_cb, LV_EVENT_CLICKED, alert);

    lv_obj_t *close_lbl = lv_label_create(close_btn);
    lv_label_set_text(close_lbl, "CLOSE");
    lv_obj_set_style_text_font(close_lbl, &lv_font_montserrat_18, 0);
    lv_obj_center(close_lbl);

    lv_color_t accent = (type == UI_ALERT_DANGER) ? UI_COL_WARN_ACCENT : UI_COL_ACCENT;

    lv_obj_set_style_border_color(alert, accent, 0);
    lv_obj_set_style_bg_color(alert_title, accent, 0);
    lv_obj_set_style_border_color(alert_title, accent, 0);
    lv_obj_set_style_border_color(close_btn, accent, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(close_lbl, accent, 0);

    ui_global.alert = alert;
}

void ui_delete_alert(void) {
    if (ui_global.alert != NULL) {
        lv_obj_delete(ui_global.alert);
        ui_global.alert = NULL;
    }
}

void ui_create_offline_tabs_content(void) {
    for (uint8_t i = 0; i < TABS_COUNT; i++) {
        lv_obj_t *container = tabs[i].container;
        lv_obj_clean(container);

        lv_obj_set_layout(container, LV_LAYOUT_NONE);
        lv_obj_remove_local_style_prop(container, LV_STYLE_FLEX_FLOW, 0);
        lv_obj_remove_local_style_prop(container, LV_STYLE_FLEX_MAIN_PLACE, 0);
        lv_obj_remove_local_style_prop(container, LV_STYLE_FLEX_CROSS_PLACE, 0);
        lv_obj_remove_local_style_prop(container, LV_STYLE_FLEX_TRACK_PLACE, 0);

        lv_obj_t *offline_box = lv_obj_create(container);
        lv_obj_set_style_bg_opa(offline_box, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_color(offline_box, UI_COL_ACCENT, 0);
        lv_obj_set_style_border_width(offline_box, 1, 0);
        lv_obj_set_style_radius(offline_box, 5, 0);
        lv_obj_set_scrollbar_mode(offline_box, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(offline_box, false);
        lv_obj_set_size(offline_box, LCD_H_RES - 10, 240);
        lv_obj_center(offline_box);

        lv_obj_t *offline_label = lv_label_create(offline_box);
        lv_label_set_text(offline_label, "WAITING FOR DATA ...");
        lv_obj_set_style_text_color(offline_label, UI_COL_WARN_ACCENT, 0);
        lv_obj_set_style_text_font(offline_label, &lv_font_montserrat_18, 0);
        lv_obj_center(offline_label);
    }
    ui_about_init_tab();
}

void ui_create_header(lv_obj_t *parent) {
    ui_global.header_obj = lv_obj_create(parent);
    lv_obj_set_style_border_width(ui_global.header_obj, 0, 0);
    lv_obj_set_style_pad_all(ui_global.header_obj, 0, 0);
    lv_obj_set_style_bg_color(ui_global.header_obj, UI_COL_CARD_BG, 0);
    lv_obj_set_style_radius(ui_global.header_obj, 0, 0);
    lv_obj_set_scrollbar_mode(ui_global.header_obj, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollable(ui_global.header_obj, false);
    lv_obj_set_size(ui_global.header_obj, 480, 30);

    ui_global.header_lbl = lv_label_create(ui_global.header_obj);
    lv_label_set_text(ui_global.header_lbl, "OFFLINE");
    lv_obj_set_style_text_color(ui_global.header_lbl, UI_COL_WARN_ACCENT, 0);
    lv_obj_set_style_text_font(ui_global.header_lbl, &lv_font_unscii_16, 0);
    lv_obj_set_pos(ui_global.header_lbl, 15, 7);

    ui_global.status_lbl = lv_label_create(ui_global.header_obj);
    lv_label_set_text(ui_global.status_lbl, "WAITING USB...");
    lv_obj_set_style_text_color(ui_global.status_lbl, UI_COL_TEXT_MUTED, 0);
    lv_obj_set_style_text_font(ui_global.status_lbl, &lv_font_montserrat_18, 0);
    lv_obj_align(ui_global.status_lbl, LV_ALIGN_TOP_RIGHT, -20, 7);

    ui_global.status_dot = lv_obj_create(ui_global.header_obj);
    lv_obj_set_size(ui_global.status_dot, 10, 10);
    lv_obj_set_style_radius(ui_global.status_dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(ui_global.status_dot, UI_COL_WARN_ACCENT, 0);
    lv_obj_set_style_border_width(ui_global.status_dot, 0, 0);
    lv_obj_align_to(ui_global.status_dot, ui_global.status_lbl, LV_ALIGN_OUT_LEFT_MID, -8, -1);
}

void ui_update_user_host(const char *user, const char *host) {
    lv_label_set_text_fmt(ui_global.header_lbl, "%s@%s", user, host);
}

void ui_set_offline(void) {
    lv_label_set_text(ui_global.header_lbl, "OFFLINE");
    lv_label_set_text(ui_global.status_lbl, "WAITING USB...");
    lv_obj_set_style_text_color(ui_global.status_lbl, UI_COL_TEXT_MUTED, 0);
    lv_obj_set_style_bg_color(ui_global.status_dot, UI_COL_WARN_ACCENT, 0);
    lv_obj_align_to(ui_global.status_dot, ui_global.status_lbl, LV_ALIGN_OUT_LEFT_MID, -8, -1);
    ui_dashboard.last_temp_sensor[0] = '\0'; // TODO: Костыль
}

void ui_set_online(const char *port) {
    lv_label_set_text(ui_global.header_lbl, "ONLINE");
    lv_label_set_text(ui_global.status_lbl, port);
    lv_obj_set_style_text_color(ui_global.status_lbl, UI_COL_TEXT_MAIN, 0);
    lv_obj_set_style_bg_color(ui_global.status_dot, UI_COL_ACCENT, 0);
    lv_obj_align_to(ui_global.status_dot, ui_global.status_lbl, LV_ALIGN_OUT_LEFT_MID, -8, -1);
}

static void draw_skew_cb(lv_event_t * e) {
    lv_obj_t * obj = lv_event_get_target(e);
    lv_layer_t * layer = lv_event_get_layer(e);

    lv_area_t c;
    lv_obj_get_coords(obj, &c);

    if (lv_obj_has_state(obj, LV_STATE_CHECKED) || lv_obj_has_state(obj, LV_STATE_PRESSED)) {
        lv_draw_line_dsc_t fill_line;
        lv_draw_line_dsc_init(&fill_line);
        fill_line.color = UI_COL_ACCENT;
        fill_line.width = 2;

        int32_t top_w = lv_area_get_width(&c) - TABS_SKEW_PX;
        for (int32_t x = 0; x <= top_w; x++) {
            fill_line.p1.x = c.x1 + TABS_SKEW_PX + x;
            fill_line.p1.y = c.y1;
            fill_line.p2.x = c.x1 + x;
            fill_line.p2.y = c.y2;
            lv_draw_line(layer, &fill_line);
        }
    }

    lv_point_precise_t pts[5] = {
        {c.x1 + TABS_SKEW_PX, c.y1},
        {c.x2,        c.y1},
        {c.x2 - TABS_SKEW_PX, c.y2},
        {c.x1,        c.y2},
        {c.x1 + TABS_SKEW_PX, c.y1}
    };

    lv_draw_line_dsc_t dsc;
    lv_draw_line_dsc_init(&dsc);
    dsc.color = UI_COL_ACCENT;
    dsc.width = 2;

    for (int i = 0; i < 4; i++) {
        dsc.p1 = pts[i];
        dsc.p2 = pts[i + 1];
        lv_draw_line(layer, &dsc);
    }
}

void ui_add_tab_button(lv_obj_t *parent, int x, int y, int w, int h, const char *text, lv_obj_t **btn, lv_obj_t **btn_label) {
    *btn = lv_obj_create(parent);
    lv_obj_remove_style_all(*btn);
    lv_obj_set_size(*btn, w, h);
    lv_obj_set_pos(*btn, x, y);
    lv_obj_set_clickable(*btn, true);
    lv_obj_add_event_cb(*btn, draw_skew_cb, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_set_style_bg_opa(*btn, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(*btn, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(*btn, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_outline_width(*btn, 0, LV_PART_MAIN | LV_STATE_FOCUS_KEY);
    lv_obj_set_style_outline_width(*btn, 0, LV_PART_MAIN | LV_STATE_FOCUSED);

    *btn_label = lv_label_create(*btn);
    lv_label_set_text(*btn_label, text);
    lv_obj_set_style_text_color(*btn_label, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_font(*btn_label, &lv_font_montserrat_16, 0);
    lv_obj_center(*btn_label);
}

static void select_tab(int active_idx) {
    lv_tileview_set_tile_by_index(ui_global.tabs_tileview, active_idx, 0, LV_ANIM_ON);
    for (int i = 0; i < TABS_COUNT; i++) {
        if (i == active_idx) {
            tabs[i].active = true;
            lv_obj_add_state(tabs[i].btn, LV_STATE_CHECKED);
            lv_obj_set_style_text_color(tabs[i].lbl, UI_COL_TEXT_DARK, 0);
        } else {
            tabs[i].active = false;
            lv_obj_remove_state(tabs[i].btn, LV_STATE_CHECKED);
            lv_obj_set_style_text_color(tabs[i].lbl, UI_COL_ACCENT, 0);
        }
    }
}

static void tab_click_cb(lv_event_t *e) {
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    select_tab(idx);
    lv_tileview_set_tile_by_index(ui_global.tabs_tileview, idx, 0, LV_ANIM_ON);
}

static void tv_scroll_cb(lv_event_t *e) {
    lv_obj_t *active_tile = lv_tileview_get_tile_active(ui_global.tabs_tileview);
    uint32_t idx = lv_obj_get_index(active_tile);
    select_tab(idx);
    lv_obj_scroll_to_view(tabs[idx].btn, LV_ANIM_ON);
}

void ui_tabs_init(lv_obj_t *parent) {
    ui_global.tabs_tileview = lv_tileview_create(parent);
    lv_obj_set_pos(ui_global.tabs_tileview, 0, 75);
    lv_obj_set_size(ui_global.tabs_tileview, 480, 250);
    lv_obj_set_style_bg_opa(ui_global.tabs_tileview, LV_OPA_TRANSP, 0);
    lv_obj_add_event_cb(ui_global.tabs_tileview, tv_scroll_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *tabs_wrap = lv_obj_create(parent);
    lv_obj_remove_style_all(tabs_wrap);
    lv_obj_set_pos(tabs_wrap, 5, 35);
    lv_obj_set_size(tabs_wrap, 480, 40);
    lv_obj_set_style_pad_all(tabs_wrap, 0, 0);
    lv_obj_set_scrollbar_mode(tabs_wrap, LV_SCROLLBAR_MODE_OFF);

    int32_t x_pos = 0;

    for (int i = 0; i < TABS_COUNT; i++) {
        lv_obj_t *container = lv_tileview_add_tile(ui_global.tabs_tileview, i, 0, LV_DIR_ALL);
        tabs[i].container = container;

        ui_add_tab_button(tabs_wrap, x_pos, 0, tabs[i].w, tabs[i].h, tabs[i].text, &tabs[i].btn, &tabs[i].lbl);
        lv_obj_add_event_cb(tabs[i].btn, tab_click_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        x_pos += (tabs[i].w - TABS_SKEW_PX);
    }
    select_tab(DEFAULT_TAB);
}

//static lv_obj_t *create_dasboard_card(lv_obj_t *parent, lv_image_dsc_t *icon, const char *title) {
//	lv_obj_t *card = lv_obj_create(parent);
//    lv_obj_remove_style_all(card);
//    lv_obj_set_width(card, 0);
//    lv_obj_set_height(card, LV_SIZE_CONTENT);
//    lv_obj_set_flex_grow(card, 1);
//    lv_obj_set_style_bg_color(card, UI_COL_CARD_BG, 0);
//    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
//    lv_obj_set_style_border_color(card, UI_COL_CARD_BORDER, 0);
//    lv_obj_set_style_border_width(card, 1, 0);
//    lv_obj_set_style_radius(card, 8, 0);
//    lv_obj_set_style_pad_all(card, 4, 0);
//    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
//    lv_obj_set_style_pad_row(card, 6, 0);
//
//    lv_obj_t *top_box = lv_obj_create(card);
//    lv_obj_remove_style_all(top_box);
//    lv_obj_set_size(top_box, lv_pct(100), LV_SIZE_CONTENT);
//    lv_obj_set_flex_flow(top_box, LV_FLEX_FLOW_ROW);
//    lv_obj_set_flex_align(top_box, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
//
//    lv_obj_t *card_icon = lv_image_create(top_box);
//    lv_image_set_src(card_icon, icon);
//
//    lv_obj_t *arc = lv_arc_create(top_box);
//    lv_obj_set_size(arc, 82, 82);
//    lv_arc_set_rotation(arc, 135);
//    lv_arc_set_bg_angles(arc, 0, 270);
//    lv_arc_set_range(arc, 0, 100);
//    lv_arc_set_value(arc, 0);
//    lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
//	  lv_obj_set_clickable(arc, false);
//    lv_obj_set_style_arc_width(arc, 8, LV_PART_MAIN);
//    lv_obj_set_style_arc_width(arc, 8, LV_PART_INDICATOR);
//    lv_obj_set_style_arc_color(arc, UI_COL_CARD_BORDER, LV_PART_MAIN);
//    lv_obj_set_style_arc_color(arc, UI_COL_ACCENT, LV_PART_INDICATOR);
//
//    lv_obj_t *val_lbl = lv_label_create(arc);
//    lv_label_set_text(val_lbl, "0%");
//    lv_obj_set_style_text_font(val_lbl, &lv_font_montserrat_16, 0);
//    lv_obj_set_style_text_color(val_lbl, lv_color_white(), 0);
//    lv_obj_center(val_lbl);
//
//    lv_obj_t *title_lbl = lv_label_create(card);
//    lv_obj_set_width(title_lbl, lv_pct(100));
//    lv_label_set_long_mode(title_lbl, LV_LABEL_LONG_WRAP);
//    lv_obj_set_style_text_align(title_lbl, LV_TEXT_ALIGN_CENTER, 0);
//    lv_label_set_text(title_lbl, titles[i]);
//    lv_obj_set_style_text_color(title_lbl, UI_COL_ACCENT, 0);
//    lv_obj_set_style_text_font(title_lbl, &lv_font_montserrat_16, 0);
//
//	return card;
//}

void ui_main_init_tab(void) {
    lv_obj_t *container = tabs[TAB_MAIN].container;
    lv_obj_clean(container);

    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(container, 2, 0);
    lv_obj_set_style_pad_hor(container, 8, 0);
    lv_obj_set_style_pad_row(container, 8, 0);

    lv_obj_t *gauges_row = lv_obj_create(container);
    lv_obj_remove_style_all(gauges_row);
    lv_obj_set_size(gauges_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(gauges_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(gauges_row, 8, 0);

    const char *titles[2]           = {"CPU OFFLOAD", "RAM USAGE"};
    const lv_image_dsc_t *icons[2]  = {&cpu64, &chip64};
    lv_obj_t **arcs[2]              = {&ui_dashboard.cpu_arc, &ui_dashboard.ram_arc};
    lv_obj_t **lbls[2]              = {&ui_dashboard.cpu_lbl, &ui_dashboard.ram_lbl};

    for (int i = 0; i < 2; i++) {
        lv_obj_t *card = lv_obj_create(gauges_row);
        lv_obj_remove_style_all(card);
        lv_obj_set_width(card, 0);
        lv_obj_set_height(card, LV_SIZE_CONTENT);
        lv_obj_set_flex_grow(card, 1);
        lv_obj_set_style_bg_color(card, UI_COL_CARD_BG, 0);
        lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(card, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_width(card, 1, 0);
        lv_obj_set_style_radius(card, 8, 0);
        lv_obj_set_style_pad_all(card, 4, 0);
        lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(card, 6, 0);

        lv_obj_t *top_box = lv_obj_create(card);
        lv_obj_remove_style_all(top_box);
        lv_obj_set_size(top_box, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(top_box, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(top_box, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

        lv_obj_t *icon = lv_image_create(top_box);
        lv_image_set_src(icon, icons[i]);

        lv_obj_t *arc_border = lv_arc_create(top_box);
        lv_obj_set_size(arc_border, 82, 82);
        lv_arc_set_rotation(arc_border, 135);
        lv_arc_set_bg_angles(arc_border, 0, 270);
        lv_obj_remove_style(arc_border, NULL, LV_PART_KNOB);
        lv_obj_remove_style(arc_border, NULL, LV_PART_INDICATOR);
        lv_obj_set_clickable(arc_border, false);
        lv_obj_set_style_arc_width(arc_border, 10, LV_PART_MAIN);
        lv_obj_set_style_arc_color(arc_border, UI_COL_CARD_BORDER, LV_PART_MAIN);

        lv_obj_t *arc = lv_arc_create(arc_border);
        lv_obj_set_size(arc, 80, 80);
        lv_obj_center(arc);
        lv_arc_set_rotation(arc, 135);
        lv_arc_set_bg_angles(arc, 0, 270);
        lv_arc_set_range(arc, 0, 100);
        lv_arc_set_value(arc, 0);
        lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
        lv_obj_set_clickable(arc, false);
        lv_obj_set_style_arc_width(arc, 8, LV_PART_MAIN);
        lv_obj_set_style_arc_width(arc, 8, LV_PART_INDICATOR);
        lv_obj_set_style_arc_color(arc, UI_COL_BG, LV_PART_MAIN);
        lv_obj_set_style_arc_color(arc, UI_COL_ACCENT, LV_PART_INDICATOR);

        lv_obj_t *val_lbl = lv_label_create(arc);
        lv_label_set_text(val_lbl, "0%");
        lv_obj_set_style_text_font(val_lbl, &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(val_lbl, lv_color_white(), 0);
        lv_obj_center(val_lbl);

        lv_obj_t *title_lbl = lv_label_create(card);
        lv_obj_set_width(title_lbl, lv_pct(100));
        lv_label_set_long_mode(title_lbl, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_align(title_lbl, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(title_lbl, titles[i]);
        lv_obj_set_style_text_color(title_lbl, UI_COL_ACCENT, 0);
        lv_obj_set_style_text_font(title_lbl, &lv_font_montserrat_16, 0);

        *arcs[i] = arc;
        *lbls[i] = val_lbl;
    }

    lv_obj_t *temp_card = lv_obj_create(container);
    lv_obj_remove_style_all(temp_card);
    lv_obj_set_size(temp_card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(temp_card, UI_COL_CARD_BG, 0);
    lv_obj_set_style_bg_opa(temp_card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(temp_card, UI_COL_CARD_BORDER, 0);
    lv_obj_set_style_border_width(temp_card, 1, 0);
    lv_obj_set_style_radius(temp_card, 8, 0);
    lv_obj_set_style_pad_all(temp_card, 10, 0);
    lv_obj_set_flex_flow(temp_card, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(temp_card, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(temp_card, 10, 0);

    lv_obj_t *temp_icon = lv_image_create(temp_card);
    lv_image_set_src(temp_icon, &temp32);

    lv_obj_t *temp_right = lv_obj_create(temp_card);
    lv_obj_remove_style_all(temp_right);
    lv_obj_set_height(temp_right, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(temp_right, 1); 
    lv_obj_set_flex_flow(temp_right, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(temp_right, 6, 0);

    lv_obj_t *temp_hdr = lv_obj_create(temp_right);
    lv_obj_remove_style_all(temp_hdr);
    lv_obj_set_size(temp_hdr, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(temp_hdr, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(temp_hdr, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    ui_dashboard.temp_label = lv_label_create(temp_hdr);
    lv_label_set_text(ui_dashboard.temp_label, "CORE THERMAL");
    lv_obj_set_style_text_color(ui_dashboard.temp_label, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_font(ui_dashboard.temp_label, &lv_font_montserrat_16, 0);

    ui_dashboard.temp_lbl = lv_label_create(temp_hdr);
    lv_label_set_text(ui_dashboard.temp_lbl, "-- °C");
    lv_obj_set_style_text_color(ui_dashboard.temp_lbl, UI_COL_TEXT_MAIN, 0);
    lv_obj_set_style_text_font(ui_dashboard.temp_lbl, &lv_font_montserrat_16, 0);

    ui_dashboard.temp_bar = lv_bar_create(temp_right);
    lv_obj_set_size(ui_dashboard.temp_bar, lv_pct(100), 10);
    lv_bar_set_range(ui_dashboard.temp_bar, 0, 100);
    lv_obj_set_style_bg_color(ui_dashboard.temp_bar, UI_COL_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_dashboard.temp_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_dashboard.temp_bar, UI_COL_ACCENT, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_dashboard.temp_bar, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_dashboard.temp_bar, 5, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_dashboard.temp_bar, UI_COL_ACCENT, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_dashboard.temp_bar, 5, LV_PART_INDICATOR);

    lv_obj_t *bot_row = lv_obj_create(container);
    lv_obj_remove_style_all(bot_row);
    lv_obj_set_size(bot_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(bot_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(bot_row, 8, 0);

    lv_obj_t *up_card = lv_obj_create(bot_row);
    lv_obj_remove_style_all(up_card);
    lv_obj_set_height(up_card, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(up_card, 1);
    lv_obj_set_style_bg_color(up_card, UI_COL_CARD_BG, 0);
    lv_obj_set_style_bg_opa(up_card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(up_card, UI_COL_CARD_BORDER, 0);
    lv_obj_set_style_border_width(up_card, 1, 0);
    lv_obj_set_style_radius(up_card, 8, 0);
    lv_obj_set_style_pad_all(up_card, 8, 0);
    lv_obj_set_flex_flow(up_card, LV_FLEX_FLOW_COLUMN);

    lv_obj_t *up_t = lv_label_create(up_card);
    lv_label_set_text(up_t, "UPTIME");
    lv_obj_set_style_text_color(up_t, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_font(up_t, &lv_font_montserrat_16, 0);

    ui_dashboard.uptime_lbl = lv_label_create(up_card);
    lv_label_set_text(ui_dashboard.uptime_lbl, "00:00:00");
    lv_obj_set_style_text_color(ui_dashboard.uptime_lbl, UI_COL_TEXT_MAIN, 0);
    lv_obj_set_style_text_font(ui_dashboard.uptime_lbl, &lv_font_montserrat_16, 0);

    lv_obj_t *net_card = lv_obj_create(bot_row);
    lv_obj_remove_style_all(net_card);
    lv_obj_set_height(net_card, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(net_card, 1);
    lv_obj_set_style_bg_color(net_card, UI_COL_CARD_BG, 0);
    lv_obj_set_style_bg_opa(net_card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(net_card, UI_COL_CARD_BORDER, 0);
    lv_obj_set_style_border_width(net_card, 1, 0);
    lv_obj_set_style_radius(net_card, 8, 0);
    lv_obj_set_style_pad_all(net_card, 8, 0);
    lv_obj_set_flex_flow(net_card, LV_FLEX_FLOW_COLUMN);

    lv_obj_t *net_hdr = lv_obj_create(net_card);
    lv_obj_remove_style_all(net_hdr);
    lv_obj_set_size(net_hdr, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(net_hdr, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(net_hdr, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *net_t = lv_label_create(net_hdr);
    lv_label_set_text(net_t, "UPLINK");
    lv_obj_set_style_text_color(net_t, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_font(net_t, &lv_font_montserrat_16, 0);

    ui_dashboard.net_led = lv_led_create(net_hdr);
    lv_obj_set_size(ui_dashboard.net_led, 10, 10);
    lv_led_set_color(ui_dashboard.net_led, lv_palette_main(LV_PALETTE_GREEN));
    lv_led_on(ui_dashboard.net_led);

    ui_dashboard.net_lbl = lv_label_create(net_card);
    lv_label_set_text(ui_dashboard.net_lbl, "192.168.1.X");
    lv_obj_set_style_text_color(ui_dashboard.net_lbl, UI_COL_TEXT_MAIN, 0);
    lv_obj_set_style_text_font(ui_dashboard.net_lbl, &lv_font_montserrat_16, 0);
}


void ui_create_sysinfo_key_vals(uint8_t entry, uint8_t count) {
    lv_obj_t *card = ui_main_info.info_entries[entry].info_card_obj;

    for (uint8_t i = 0; i < count; i++) {
        lv_obj_t *row = lv_obj_create(card);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(row, 8, 0);

        lv_obj_t *key_lbl = lv_label_create(row);
        lv_obj_set_width(key_lbl, 110);
        lv_obj_set_style_text_color(key_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(key_lbl, &monospacereg_16, 0);
        lv_label_set_text(key_lbl, "--");

        lv_obj_t *val_lbl = lv_label_create(row);
        lv_obj_set_flex_grow(val_lbl, 1);
        lv_obj_set_style_text_color(val_lbl, UI_COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(val_lbl, &monospacereg_16, 0);
        lv_label_set_text(val_lbl, "--");

        ui_main_info.info_entries[entry].key_val_entries[i].key_lbl = key_lbl;
        ui_main_info.info_entries[entry].key_val_entries[i].val_lbl = val_lbl;
    }
}

void ui_create_sysinfo_cards(uint8_t count) {
    lv_obj_t *container = tabs[TAB_SYS_INFO].container;
    lv_obj_clean(container);

    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(container, 8, 0);
    lv_obj_set_style_pad_row(container, 8, 0);

    ui_main_info.count = count;
    for (uint8_t i = 0; i < count; i++) {
        lv_obj_t *card = lv_obj_create(container);
        lv_obj_remove_style_all(card);
        lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_style_bg_color(card, UI_COL_CARD_BG, 0);
        lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(card, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_width(card, 1, 0);
        lv_obj_set_style_radius(card, 8, 0);
        lv_obj_set_style_pad_all(card, 10, 0);
        lv_obj_set_scrollbar_mode(card, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(card, false);
        
        lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(card, 6, 0);

        lv_obj_t *info_title_lbl = lv_label_create(card);
        lv_label_set_text(info_title_lbl, "---");
        lv_obj_set_width(info_title_lbl, lv_pct(100));
        lv_obj_set_style_text_color(info_title_lbl, UI_COL_ACCENT, 0);
        lv_obj_set_style_text_font(info_title_lbl, &lv_font_montserrat_18, 0);
        lv_obj_set_style_text_letter_space(info_title_lbl, 1, 0);
        lv_obj_set_style_border_color(info_title_lbl, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_side(info_title_lbl, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_width(info_title_lbl, 1, 0);
        lv_obj_set_style_pad_bottom(info_title_lbl, 4, 0);

        ui_main_info.info_entries[i].info_card_obj = card;
        ui_main_info.info_entries[i].info_title_lbl = info_title_lbl;
    }
}

void ui_update_sysinfo_tile(uint8_t entry, const char *title) {
    lv_obj_t *info_title_lbl = ui_main_info.info_entries[entry].info_title_lbl; 
    lv_label_set_text(info_title_lbl, title);
}

void ui_update_sysinfo_key_val(uint8_t entry, uint8_t row, const char *key, const char *val) {
    lv_obj_t *key_lbl = ui_main_info.info_entries[entry].key_val_entries[row].key_lbl;
    lv_obj_t *val_lbl = ui_main_info.info_entries[entry].key_val_entries[row].val_lbl; 

    lv_label_set_text_fmt(key_lbl, "%s:", key);
    lv_label_set_text(val_lbl, val);
}

void ui_update_sysinfo(const new_pc_info_t *pc_info) {
    char bytes_h[16];
    
    for (uint8_t i = 0; i < pc_info->count; i++) {
        ui_update_sysinfo_tile(i, pc_info->pc_info_entry[i].info_title);
        for (uint8_t j = 0; j < pc_info->pc_info_entry[i].count; j++) {
            const char *key = pc_info->pc_info_entry[i].pc_info_key_val_entries[j].key;
            const char *val = pc_info->pc_info_entry[i].pc_info_key_val_entries[j].val;
            
            if (strcmp(key, "PORT") == 0) {
                ui_set_online(val);
            }

            if ((strcmp(key, "TX") == 0) || (strcmp(key, "RX") == 0) || (strcmp(key, "RAM") == 0)) {
                uint64_t bytes = strtoull(val, NULL, 10);
                format_bytes(bytes, bytes_h, sizeof(bytes_h));
                ui_update_sysinfo_key_val(i, j, key, bytes_h);
            } else {
                ui_update_sysinfo_key_val(i, j, key, val);
            }

            if (strcmp(key, "LOCAL IP") == 0) {
                lv_label_set_text(ui_dashboard.net_lbl, val);
            }

            if (strcmp(key, "UPTIME") == 0) {
                lv_label_set_text(ui_dashboard.uptime_lbl, val);
            }

            if (strcmp(key, "INTERNET") == 0) {
                if (strcmp(val, "Yes") == 0) {
                    lv_led_set_color(ui_dashboard.net_led, lv_palette_main(LV_PALETTE_GREEN));
                } else if (strcmp(val, "No") == 0) {
                    lv_led_set_color(ui_dashboard.net_led, lv_palette_main(LV_PALETTE_RED));
                }
            }
        }
    }
}

void ui_sysinfo_init_tab(const new_pc_info_t *new_pc_info) {
    lv_obj_t *container = tabs[TAB_SYS_INFO].container;
    lv_obj_clean(container);
    memset(ui_main_info.info_entries, 0, sizeof(ui_main_info.info_entries));
    
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(container, 8, 0);
    lv_obj_set_style_pad_row(container, 8, 0);

    ui_create_sysinfo_cards(new_pc_info->count);
    for (uint8_t i = 0; i < new_pc_info->count; i++) {
        ui_create_sysinfo_key_vals(i, new_pc_info->pc_info_entry[i].count);
    }
}


void ui_cpu_init_tab(const cpu_info_t *cpu_info) {
lv_obj_t *container = tabs[TAB_CPU].container;
    lv_obj_clean(container);
    memset(ui_cpu.cpu_cores, 0, sizeof(ui_cpu.cpu_cores));
    ui_create_cpu_chart(container, cpu_info->cpu_name);

    ui_cpu.cores_load_grid  = lv_obj_create(container);
    lv_obj_set_size(ui_cpu.cores_load_grid, 480, 105);
    lv_obj_set_pos(ui_cpu.cores_load_grid, 0, 0);
    lv_obj_set_style_bg_opa(ui_cpu.cores_load_grid, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(ui_cpu.cores_load_grid, 0, 0);
    lv_obj_set_style_pad_all(ui_cpu.cores_load_grid, 0, 0);
    lv_obj_set_style_pad_right(ui_cpu.cores_load_grid, 8, 0);
    lv_obj_set_scroll_dir(ui_cpu.cores_load_grid, LV_DIR_VER);

    ui_create_cpu_cores_grid(ui_cpu.cores_load_grid, cpu_info->cores_count);
}

void ui_ram_init_tab(void) {
    lv_obj_t *container = tabs[TAB_RAM].container; 
    lv_obj_clean(container);

    ui_create_ram_stats(container);
    ui_create_ram_chart(container);
}

void ui_create_ram_stats(lv_obj_t *parent) {
    ui_ram.ram_stats_container = lv_obj_create(parent);
    lv_obj_set_size(ui_ram.ram_stats_container, 480, 105);
    lv_obj_set_pos(ui_ram.ram_stats_container, 0, 0);
    lv_obj_set_style_bg_opa(ui_ram.ram_stats_container, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(ui_ram.ram_stats_container, 0, 0);
    lv_obj_set_style_pad_all(ui_ram.ram_stats_container, 10, 0);
    lv_obj_set_scrollbar_mode(ui_ram.ram_stats_container, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollable(ui_ram.ram_stats_container, false);

    lv_obj_t *ram_icon = lv_image_create(ui_ram.ram_stats_container);
    lv_image_set_src(ram_icon, &chip64);
    lv_obj_align(ram_icon, LV_ALIGN_LEFT_MID, 0, 0);

    const int right_x = 80;
    const int right_w = 375;

    // 1-я строка столбика (y = 0)
    lv_obj_t *lbl_used = lv_label_create(ui_ram.ram_stats_container);
    lv_label_set_text(lbl_used, "Total: 0.0 GB");
    lv_obj_set_style_text_color(lbl_used, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_font(lbl_used, &lv_font_montserrat_16, 0);
    lv_obj_set_pos(lbl_used, right_x, 0);

    // 2-я строка столбика (y = 21)
    lv_obj_t *lbl_free = lv_label_create(ui_ram.ram_stats_container);
    lv_label_set_text(lbl_free, "Free: 0.0 GB");
    lv_obj_set_style_text_color(lbl_free, UI_COL_TEXT_MAIN, 0);
    lv_obj_set_style_text_font(lbl_free, &lv_font_montserrat_16, 0);
    lv_obj_set_pos(lbl_free, right_x, 21);

    // 3-я строка столбика (y = 42)
    lv_obj_t *lbl_avail = lv_label_create(ui_ram.ram_stats_container);
    lv_label_set_text(lbl_avail, "Avail: 0.0 GB");
    lv_obj_set_style_text_color(lbl_avail, UI_COL_TEXT_MUTED, 0);
    lv_obj_set_style_text_font(lbl_avail, &lv_font_montserrat_16, 0);
    lv_obj_set_pos(lbl_avail, right_x, 42);

    // Прогресс-бар сразу под столбиком (y = 66, высота 16 -> нижний край на 82 из 85)
    lv_obj_t *ram_bar = lv_bar_create(ui_ram.ram_stats_container);
    lv_obj_set_size(ram_bar, right_w, 16);
    lv_obj_set_pos(ram_bar, right_x, 66);
    lv_bar_set_range(ram_bar, 0, 100);
    lv_bar_set_value(ram_bar, 0, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ram_bar, UI_COL_BG, LV_PART_MAIN);
    lv_obj_set_style_border_color(ram_bar, UI_COL_ACCENT, LV_PART_MAIN);
    lv_obj_set_style_border_width(ram_bar, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ram_bar, 4, LV_PART_MAIN);
    lv_obj_set_style_radius(ram_bar, 4, LV_PART_INDICATOR);

    ui_ram.lbl_used = lbl_used;
    ui_ram.lbl_free = lbl_free;
    ui_ram.lbl_avail = lbl_avail;
    ui_ram.ram_bar = ram_bar;
}


static const ctrl_map_t ctrl_map[] = {
    { .cmd = CTRL_CMD_VOL_DOWN, .tag = 1, .payload = 1 },
    { .cmd = CTRL_CMD_VOL_UP,   .tag = 1, .payload = 2 },
    { .cmd = CTRL_CMD_VOL_MUTE, .tag = 1, .payload = 3 },

    { .cmd = CTRL_CMD_PREV,     .tag = 2, .payload = 1 },
    { .cmd = CTRL_CMD_PLAY,     .tag = 2, .payload = 2 },
    { .cmd = CTRL_CMD_STOP,     .tag = 2, .payload = 3 },
    { .cmd = CTRL_CMD_PAUSE,    .tag = 2, .payload = 4 },
    { .cmd = CTRL_CMD_NEXT,     .tag = 2, .payload = 5 }
};

static void control_btn_cb(lv_event_t * e) {
    ctrl_cmd_t cmd = (ctrl_cmd_t)(intptr_t)lv_event_get_user_data(e);

    for (size_t i = 0; i < sizeof(ctrl_map) / sizeof(ctrl_map[0]); i++) {
        if (ctrl_map[i].cmd == cmd) {
            usb_send_packet(ctrl_map[i].tag, &ctrl_map[i].payload, sizeof(ctrl_map[i].payload));
        }
    }
}

static lv_obj_t *create_ctrl_btn(lv_obj_t *parent, const char *text, lv_color_t accent_col, ctrl_cmd_t cmd) {
    lv_obj_t *btn = lv_obj_create(parent);
    lv_obj_remove_style_all(btn);
    lv_obj_set_height(btn, 46);
    lv_obj_set_flex_grow(btn, 1);
    lv_obj_set_clickable(btn, true);

    lv_obj_set_style_bg_color(btn, UI_COL_BG, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(btn, accent_col, LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(btn, 2, LV_STATE_DEFAULT);
    lv_obj_set_style_radius(btn, 6, LV_STATE_DEFAULT);

    lv_obj_set_style_bg_color(btn, accent_col, LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, LV_STATE_PRESSED);

    lv_obj_t *lbl = lv_label_create(btn);
    lv_label_set_text(lbl, text);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(lbl, accent_col, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(lbl, UI_COL_TEXT_MAIN, LV_STATE_DEFAULT);
    lv_obj_center(lbl);

    lv_obj_add_event_cb(btn, control_btn_cb, LV_EVENT_CLICKED, (void *)(intptr_t)cmd);
    return btn;
}

static lv_obj_t * create_ctrl_card(lv_obj_t *parent, const char *title) {
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(card, UI_COL_CARD_BG, 0);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(card, UI_COL_CARD_BORDER, 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 8, 0);
    lv_obj_set_style_pad_all(card, 10, 0);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 8, 0);

    lv_obj_t *lbl_title = lv_label_create(card);
    lv_label_set_text(lbl_title, title);
    lv_obj_set_style_text_color(lbl_title, UI_COL_TEXT_MUTED, 0);
    lv_obj_set_style_text_font(lbl_title, &lv_font_montserrat_16, 0);

    lv_obj_t *btn_row = lv_obj_create(card);
    lv_obj_remove_style_all(btn_row);
    lv_obj_set_size(btn_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(btn_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(btn_row, 10, 0);

    return btn_row;
}

void ui_tab_control_init(void) {
    lv_obj_t *container = tabs[TAB_CONTROL].container;
    lv_obj_clean(container);

    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(container, 8, 0);
    lv_obj_set_style_pad_row(container, 10, 0);

    lv_obj_t *row_volume = create_ctrl_card(container, "VOLUME CONTROL");
    create_ctrl_btn(row_volume, "VOL -", UI_COL_ACCENT,      CTRL_CMD_VOL_DOWN);
    create_ctrl_btn(row_volume, "VOL +", UI_COL_ACCENT,      CTRL_CMD_VOL_UP);
    create_ctrl_btn(row_volume, "TOGGLE MUTE",  UI_COL_WARN_ACCENT, CTRL_CMD_VOL_MUTE);
    
    lv_obj_t *row_song = create_ctrl_card(container, "MULTIMEDIA CONTROL");
    create_ctrl_btn(row_song, LV_SYMBOL_PREV, UI_COL_ACCENT, CTRL_CMD_PREV);
    create_ctrl_btn(row_song, LV_SYMBOL_PLAY, UI_COL_ACCENT, CTRL_CMD_PLAY);
    create_ctrl_btn(row_song, LV_SYMBOL_STOP, UI_COL_WARN_ACCENT, CTRL_CMD_STOP);
    create_ctrl_btn(row_song, LV_SYMBOL_PAUSE, UI_COL_ACCENT, CTRL_CMD_PAUSE);
    create_ctrl_btn(row_song, LV_SYMBOL_NEXT, UI_COL_ACCENT, CTRL_CMD_NEXT);

    //lv_obj_t *row_power = create_ctrl_card(container, "SYSTEM POWER");
    //create_ctrl_btn(row_power, "REBOOT",    UI_COL_ACCENT,      CTRL_CMD_REBOOT);
    //create_ctrl_btn(row_power, "SHUTDOWN",  UI_COL_WARN_ACCENT, CTRL_CMD_SHUTDOWN);
}


void ui_create_cpu_chart(lv_obj_t *parent, const char *cpu_name) {
    ui_cpu.cpu_chart = lv_chart_create(parent);
    lv_obj_set_size(ui_cpu.cpu_chart, LCD_H_RES -5, 135);
    lv_obj_set_pos(ui_cpu.cpu_chart, 2, 110);

    lv_obj_set_style_bg_color(ui_cpu.cpu_chart, UI_COL_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cpu.cpu_chart, LV_OPA_COVER, LV_PART_MAIN);

    lv_chart_set_type(ui_cpu.cpu_chart, LV_CHART_TYPE_BAR);
    lv_chart_set_update_mode(ui_cpu.cpu_chart, LV_CHART_UPDATE_MODE_SHIFT);
    lv_chart_set_point_count(ui_cpu.cpu_chart, 135);
    lv_chart_set_range(ui_cpu.cpu_chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    lv_obj_set_style_pad_column(ui_cpu.cpu_chart, -2, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cpu.cpu_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(ui_cpu.cpu_chart, 0, LV_PART_MAIN);
    ui_cpu.cpu_ser = lv_chart_add_series(ui_cpu.cpu_chart, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
    //ui_cpu.cpu_ser = lv_chart_add_series(ui_cpu.cpu_chart, UI_COL_ACCENT, LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_all_value(ui_cpu.cpu_chart, ui_cpu.cpu_ser, 0);
    lv_obj_set_style_border_color(ui_cpu.cpu_chart, UI_COL_CARD_BORDER, 0);
    lv_obj_set_style_line_color(ui_cpu.cpu_chart, UI_COL_CARD_BORDER, LV_PART_MAIN);

    ui_cpu.cpu_utilization_lbl = lv_label_create(ui_cpu.cpu_chart);
    lv_obj_align(ui_cpu.cpu_utilization_lbl, LV_ALIGN_TOP_LEFT, 2, 2);
    lv_label_set_text(ui_cpu.cpu_utilization_lbl, "CPU utilization: --%");
    lv_obj_set_style_text_color(ui_cpu.cpu_utilization_lbl, UI_COL_WARN_ACCENT, 0);
    lv_obj_set_style_text_font(ui_cpu.cpu_utilization_lbl, &lv_font_unscii_16, 0);

    lv_obj_t *lbl_cpu_name = lv_label_create(ui_cpu.cpu_chart);
    lv_obj_align(lbl_cpu_name, LV_ALIGN_TOP_LEFT, 2, 23);
    lv_label_set_text(lbl_cpu_name, cpu_name);
    lv_obj_set_style_text_color(lbl_cpu_name, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_font(lbl_cpu_name, &lv_font_montserrat_16, 0);

    lv_obj_set_style_line_dash_width(ui_cpu.cpu_chart, 4, LV_PART_MAIN);
    lv_obj_set_style_line_dash_gap(ui_cpu.cpu_chart, 4, LV_PART_MAIN);
}

void ui_create_cpu_cores_grid(lv_obj_t *parent, uint8_t count) {
    ui_cpu.cores_count = count;
    
    int cols = (count > 2) ? 2 : 1;
    const int offset_x = 5;
    const int offset_y = 2;
    const int area_w = LCD_H_RES - 10;
    const int gap_x = 10;
    const int gap_y = 6;
    const int row_h = 48;

    int col_w = (area_w - gap_x * (cols - 1)) / cols;

    for (uint8_t i = 0; i < count; i++) {
        int col = i % cols;
        int row = i / cols;

        int x = offset_x + col * (col_w + gap_x);
        int y = offset_y + row * (row_h + gap_y);

        lv_obj_t *row_cont = lv_obj_create(parent);
        lv_obj_set_size(row_cont, col_w, row_h);
        lv_obj_set_pos(row_cont, x, y);
        lv_obj_set_style_bg_color(row_cont, UI_COL_CARD_BG, 0);
        lv_obj_set_style_border_color(row_cont, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_width(row_cont, 1, 0);
        lv_obj_set_style_radius(row_cont, 8, 0);
        lv_obj_set_style_pad_hor(row_cont, 8, 0);
        lv_obj_set_style_pad_ver(row_cont, 2, 0);
        lv_obj_set_scrollbar_mode(row_cont, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(row_cont, false);

        lv_obj_t *lbl_name = lv_label_create(row_cont);
        lv_label_set_text_fmt(lbl_name, "C%u", i+1);
        lv_obj_set_style_text_color(lbl_name, UI_COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(lbl_name, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_name, LV_ALIGN_TOP_LEFT, 0, 0);

        lv_obj_t *lbl_pct = lv_label_create(row_cont);
        lv_label_set_text(lbl_pct, "0%");
        lv_obj_set_style_text_color(lbl_pct, UI_COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(lbl_pct, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_pct, LV_ALIGN_TOP_RIGHT, 0, 0);

        int bar_w = col_w - 95;
        int bar_h = (row_h > 24) ? 12 : 8;

        lv_obj_t *bar = lv_bar_create(row_cont);
        lv_obj_set_size(bar, bar_w, bar_h);
        lv_obj_align(bar, LV_ALIGN_TOP_LEFT, 34, 4);
        lv_bar_set_range(bar, 0, 100);
        lv_bar_set_value(bar, 0, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(bar, UI_COL_BG, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_color(bar, UI_COL_ACCENT, LV_PART_MAIN);
        lv_obj_set_style_border_width(bar, 1, LV_PART_MAIN);
        lv_obj_set_style_radius(bar, 5, LV_PART_MAIN);
        lv_obj_set_style_bg_color(bar, UI_COL_ACCENT, LV_PART_INDICATOR);
        lv_obj_set_style_radius(bar, 5, LV_PART_INDICATOR);

        lv_obj_t *lbl_clock = lv_label_create(row_cont);
        lv_label_set_text(lbl_clock, "0%");
        lv_obj_set_style_text_color(lbl_clock, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_clock, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_clock, LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_label_set_text(lbl_clock, "-- MHz");

        ui_cpu.cpu_cores[i].core_load_bar = bar;
        ui_cpu.cpu_cores[i].core_load_lbl = lbl_pct;
        ui_cpu.cpu_cores[i].core_clock_lbl = lbl_clock;
    }
}

void ui_update_cpu_cores_usage(uint8_t core, uint8_t usage, uint16_t clock) {
    lv_label_set_text_fmt(ui_cpu.cpu_cores[core].core_load_lbl, "%u%%", usage);
    lv_label_set_text_fmt(ui_cpu.cpu_cores[core].core_clock_lbl, LV_SYMBOL_SHUFFLE " %u MHz", clock);
    lv_bar_set_value(ui_cpu.cpu_cores[core].core_load_bar, usage, LV_ANIM_ON);
    lv_obj_set_style_bg_color(ui_cpu.cpu_cores[core].core_load_bar, usage > 80 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT, LV_PART_INDICATOR);
}

void ui_update_cpu_usage(uint8_t total_usage) {
    lv_chart_set_next_value(ui_cpu.cpu_chart, ui_cpu.cpu_ser, total_usage);
    lv_label_set_text_fmt(ui_cpu.cpu_utilization_lbl, "CPU Utilization: %u%%", total_usage);
    lv_arc_set_value(ui_dashboard.cpu_arc, total_usage);
    lv_obj_set_style_arc_color(ui_dashboard.cpu_arc, total_usage > 80 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT, LV_PART_INDICATOR);
    lv_label_set_text_fmt(ui_dashboard.cpu_lbl, "%u%%", total_usage);
}

void ui_update_cpu(const cpu_info_t *cpu_info) {
    ui_update_cpu_usage(cpu_info->total_usage);
    
    for (uint8_t i = 0; i < cpu_info->cores_count; i++) {
        ui_update_cpu_cores_usage(i, cpu_info->cpu_core[i].usage, cpu_info->cpu_core[i].clock);
    }
}

void ui_clean_cpu_cores(void) {
    if (tabs[TAB_CPU].container) {
        lv_obj_clean(tabs[TAB_CPU].container);
    }
    memset(ui_cpu.cpu_cores, 0, sizeof(ui_cpu.cpu_cores));
    ui_cpu.cores_count = 0;
}


void ui_create_ram_chart(lv_obj_t *parent) {
    ui_ram.ram_chart = lv_chart_create(parent);
    lv_obj_set_size(ui_ram.ram_chart, 475, 135);
    lv_obj_set_pos(ui_ram.ram_chart, 2, 110);

    lv_obj_set_style_bg_color(ui_ram.ram_chart, UI_COL_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_ram.ram_chart, LV_OPA_COVER, LV_PART_MAIN);

    lv_chart_set_type(ui_ram.ram_chart, LV_CHART_TYPE_BAR);
    lv_chart_set_update_mode(ui_ram.ram_chart, LV_CHART_UPDATE_MODE_SHIFT);
    lv_chart_set_point_count(ui_ram.ram_chart, 135);
    lv_chart_set_range(ui_ram.ram_chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    lv_obj_set_style_pad_column(ui_ram.ram_chart, -2, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_ram.ram_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(ui_ram.ram_chart, -2, LV_PART_MAIN);
    ui_ram.ram_ser = lv_chart_add_series(ui_ram.ram_chart, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_all_value(ui_ram.ram_chart, ui_ram.ram_ser, 0);
    lv_obj_set_style_border_color(ui_ram.ram_chart, UI_COL_CARD_BORDER, 0);
    lv_obj_set_style_line_color(ui_ram.ram_chart, UI_COL_CARD_BORDER, LV_PART_MAIN);
    lv_obj_set_style_line_dash_width(ui_ram.ram_chart, 4, LV_PART_MAIN);
    lv_obj_set_style_line_dash_gap(ui_ram.ram_chart, 4, LV_PART_MAIN);

    ui_ram.ram_utilization_lbl = lv_label_create(ui_ram.ram_chart);
    lv_obj_align(ui_ram.ram_utilization_lbl, LV_ALIGN_TOP_LEFT, 2, 2);
    lv_label_set_text(ui_ram.ram_utilization_lbl, "Memory utilization: --%");
    lv_obj_set_style_text_color(ui_ram.ram_utilization_lbl, UI_COL_WARN_ACCENT, 0);
    lv_obj_set_style_text_font(ui_ram.ram_utilization_lbl, &lv_font_unscii_16, 0);
    lv_obj_set_pos(ui_ram.ram_utilization_lbl, 10, 5);

}

void ui_update_ram_stats(const ram_stats_t *ram_stats) {
    char total_h[STR_LENGTH];
    char free_h[STR_LENGTH];
    char avail_h[STR_LENGTH];

    format_bytes(ram_stats->total, total_h, sizeof(total_h));
    format_bytes(ram_stats->free, free_h, sizeof(free_h));
    format_bytes(ram_stats->avail, avail_h, sizeof(avail_h));

    lv_label_set_text_fmt(ui_ram.lbl_used, "Total: %s", total_h);
    lv_label_set_text_fmt(ui_ram.lbl_free, "Free: %s", free_h);
    lv_label_set_text_fmt(ui_ram.lbl_avail, "Avail: %s", avail_h);
    lv_label_set_text_fmt(ui_ram.ram_utilization_lbl, "Memory utilization: %u%%", ram_stats->usage);

    lv_bar_set_value(ui_ram.ram_bar, ram_stats->usage, LV_ANIM_ON);
    lv_obj_set_style_bg_color(ui_ram.ram_bar, ram_stats->usage > 80 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT, LV_PART_INDICATOR);

    lv_chart_set_next_value(ui_ram.ram_chart, ui_ram.ram_ser, ram_stats->usage);

    lv_arc_set_value(ui_dashboard.ram_arc, ram_stats->usage);
    lv_label_set_text_fmt(ui_dashboard.ram_lbl, "%u%%", ram_stats->usage);
    lv_obj_set_style_arc_color(ui_dashboard.ram_arc, ram_stats->usage > 80 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT, LV_PART_INDICATOR);
}


void ui_create_temperature_entries(uint8_t count) {
    memset(ui_temp.temp_entries, 0, sizeof(ui_temp.temp_entries));

    lv_obj_t *parent = tabs[TAB_SENSORS].container;
    lv_obj_clean(parent);

    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(parent, 10, 0);
    lv_obj_set_style_pad_hor(parent, 5, 0);
    lv_obj_set_style_pad_ver(parent, 8, 0);

    ui_temp.sensors_count = count;
    int32_t row_w = LCD_H_RES - 10;

    for (uint8_t i = 0; i < count; i++) {
        lv_obj_t *entry_obj = lv_obj_create(parent);

        lv_obj_set_size(entry_obj, row_w, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(entry_obj, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(entry_obj, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
        lv_obj_set_style_pad_column(entry_obj, 12, 0);

        lv_obj_set_style_bg_color(entry_obj, UI_COL_CARD_BG, 0);
        lv_obj_set_style_border_color(entry_obj, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_width(entry_obj, 1, 0);
        lv_obj_set_style_radius(entry_obj, 10, 0);
        lv_obj_set_style_pad_hor(entry_obj, 10, 0);
        lv_obj_set_style_pad_ver(entry_obj, 10, 0);
        lv_obj_set_scrollbar_mode(entry_obj, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(entry_obj, false);

        ui_temp.temp_entries[i].sensor_icon = lv_image_create(entry_obj);
        lv_image_set_src(ui_temp.temp_entries[i].sensor_icon, &temp64);

        lv_obj_t *right_col = lv_obj_create(entry_obj);
        lv_obj_remove_style_all(right_col);
        lv_obj_set_height(right_col, LV_SIZE_CONTENT);
        lv_obj_set_flex_grow(right_col, 1);
        lv_obj_set_flex_flow(right_col, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(right_col, 6, 0);

        ui_temp.temp_entries[i].sensor_name = lv_label_create(right_col);
        lv_label_set_text(ui_temp.temp_entries[i].sensor_name, "---");
        lv_obj_set_width(ui_temp.temp_entries[i].sensor_name, lv_pct(100));
        lv_obj_set_style_text_color(ui_temp.temp_entries[i].sensor_name, UI_COL_ACCENT, 0);
        lv_obj_set_style_text_font(ui_temp.temp_entries[i].sensor_name, &lv_font_montserrat_18, 0);
        lv_obj_set_style_text_letter_space(ui_temp.temp_entries[i].sensor_name, 1, 0);
        lv_obj_set_style_border_color(ui_temp.temp_entries[i].sensor_name, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_side(ui_temp.temp_entries[i].sensor_name, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_width(ui_temp.temp_entries[i].sensor_name, 1, 0);
        lv_obj_set_style_pad_bottom(ui_temp.temp_entries[i].sensor_name, 4, 0);

        ui_temp.temp_entries[i].temp_entry = right_col;
    }
}

void ui_create_temperature_values_entries(uint8_t entry, uint8_t count) {
    memset(ui_temp.temp_entries[entry].temp_values, 0, sizeof(ui_temp.temp_entries[entry].temp_values));
    lv_obj_t *parent_entry = ui_temp.temp_entries[entry].temp_entry;

    for (uint8_t i = 0; i < count; i++) {
        lv_obj_t *row = lv_obj_create(parent_entry);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(row, 8, 0);

        lv_obj_t *sensor_name_lbl = lv_label_create(row);
        lv_label_set_text(sensor_name_lbl, "Package id 0");
        lv_label_set_long_mode(sensor_name_lbl, LV_LABEL_LONG_DOT);
        lv_obj_set_width(sensor_name_lbl, 118);
        lv_obj_set_style_text_color(sensor_name_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(sensor_name_lbl, &lv_font_montserrat_16, 0);

        lv_obj_t *temp_bar = lv_bar_create(row);
        lv_obj_set_height(temp_bar, 10);
        lv_obj_set_flex_grow(temp_bar, 1);
        lv_bar_set_range(temp_bar, 0, 100);
        lv_bar_set_value(temp_bar, 45, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(temp_bar, UI_COL_BG, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(temp_bar, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_color(temp_bar, UI_COL_ACCENT, LV_PART_MAIN);
        lv_obj_set_style_border_width(temp_bar, 1, LV_PART_MAIN);
        lv_obj_set_style_radius(temp_bar, 5, LV_PART_MAIN);
        lv_obj_set_style_bg_color(temp_bar, UI_COL_ACCENT, LV_PART_INDICATOR);
        lv_obj_set_style_radius(temp_bar, 5, LV_PART_INDICATOR);

        lv_obj_t *temp_value_lbl = lv_label_create(row);
        lv_label_set_text(temp_value_lbl, "40.0 °C");
        lv_obj_set_width(temp_value_lbl, 68);
        lv_obj_set_style_text_align(temp_value_lbl, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_style_text_color(temp_value_lbl, UI_COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(temp_value_lbl, &lv_font_montserrat_16, 0);

        ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl = sensor_name_lbl;
        ui_temp.temp_entries[entry].temp_values[i].temp_bar = temp_bar;
        ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl = temp_value_lbl;

    }
}

void ui_temperature_init_tab(const temp_info_t *temp_info) {
    ui_create_temperature_entries(temp_info->count);

    for (uint8_t i = 0; i < temp_info->count; i++) {
        ui_create_temperature_values_entries(i, temp_info->temp_sensor[i].count);
    }
}

void ui_update_temperature_entry(uint8_t entry, const char *name) {
    lv_label_set_text(ui_temp.temp_entries[entry].sensor_name, name); 
}

void ui_update_temperature_entry_values(uint8_t entry, uint8_t row, uint32_t temp_max, uint32_t temp_input, uint8_t temp_value, const char *temp_label) {
    char temp_h[STR_LENGTH];

    snprintf(temp_h, sizeof(temp_h), "%.1f °C", temp_input / 1000.0F);
    lv_label_set_text(ui_temp.temp_entries[entry].temp_values[row].sensor_name_lbl, temp_label);
    lv_label_set_text(ui_temp.temp_entries[entry].temp_values[row].temp_value_lbl, temp_h);
    lv_bar_set_value(ui_temp.temp_entries[entry].temp_values[row].temp_bar, temp_value, LV_ANIM_ON);
    lv_obj_set_style_bg_color(ui_temp.temp_entries[entry].temp_values[row].temp_bar, temp_value > 80 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT, LV_PART_INDICATOR);

    const char *sensors[] = {
        "Package id 0",
        "Core 0",
        "Tctl",
        "cpu_thermal",
        "Tdie",
        "soc_thermal"
    };

    const size_t sensors_len = sizeof(sensors) / sizeof(sensors[0]);

    if (temp_label != NULL) {
        for (size_t i = 0; i < sensors_len; i++) {
            if (strcmp(temp_label, sensors[i]) == 0) {
                if (ui_dashboard.last_temp_sensor[0] == '\0') {
                    snprintf(ui_dashboard.last_temp_sensor, sizeof(ui_dashboard.last_temp_sensor), "%s", temp_label);
                }

                if (strcmp(temp_label, ui_dashboard.last_temp_sensor) == 0) {
                    lv_label_set_text_fmt(ui_dashboard.temp_label, "Sensor: %s", temp_label);
                    lv_label_set_text(ui_dashboard.temp_lbl, temp_h);
                    lv_bar_set_value(ui_dashboard.temp_bar, temp_value, LV_ANIM_ON);
                    lv_obj_set_style_bg_color(ui_dashboard.temp_bar, temp_value > 75 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT,  LV_PART_INDICATOR);
                }
                break;
            }
        }
    }
}

void ui_update_temperature(const temp_info_t *temp_info) {
    for (uint8_t i = 0; i < temp_info->count; i++) {
        ui_update_temperature_entry(i, temp_info->temp_sensor[i].sensor_name);
        for (uint8_t j = 0; j < temp_info->temp_sensor[i].count; j++) {
            ui_update_temperature_entry_values(i, j, 
                    temp_info->temp_sensor[i].sensor_values[j].temp_max,
                    temp_info->temp_sensor[i].sensor_values[j].temp_input,
                    temp_info->temp_sensor[i].sensor_values[j].temp_value,
                    temp_info->temp_sensor[i].sensor_values[j].temp_label
            );
        }
    }
}


void ui_disks_init_tab(const disk_info_t *disk_info) {
    ui_create_disks_entries(disk_info->count);
}

void ui_create_disks_entries(uint8_t disks_count) {
    lv_obj_t *container = tabs[TAB_DISKS].container;
    lv_obj_clean(container);
    memset(ui_disk.disks, 0, sizeof(ui_disk.disks));

    const int area_w = 460;
    const int gap_x = 4;
    const int gap_y = 8;
    const int row_h = 98;
    const int content_x = 64;

    ui_disk.count = disks_count;

    for (uint8_t i = 0; i < disks_count; i++) {
        int x = gap_x;
        int y = gap_y + i * (row_h + gap_y);

        lv_obj_t *disk_card_obj = lv_obj_create(container);
        lv_obj_set_size(disk_card_obj, area_w, row_h);
        lv_obj_set_pos(disk_card_obj, x, y);
        lv_obj_set_style_bg_color(disk_card_obj, UI_COL_CARD_BG, 0);
        lv_obj_set_style_border_color(disk_card_obj, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_width(disk_card_obj, 1, 0);
        lv_obj_set_style_radius(disk_card_obj, 10, 0);
        lv_obj_set_style_pad_hor(disk_card_obj, 10, 0);
        lv_obj_set_style_pad_ver(disk_card_obj, 6, 0);
        lv_obj_set_scrollbar_mode(disk_card_obj, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(disk_card_obj, false);

        lv_obj_t *disk_icon = lv_image_create(disk_card_obj);
        lv_image_set_src(disk_icon, &hdd64);
        lv_obj_align(disk_icon, LV_ALIGN_LEFT_MID, -5, 0);

        lv_obj_t *disk_name_lbl = lv_label_create(disk_card_obj);
        lv_label_set_text(disk_name_lbl, "--");
        lv_obj_set_style_text_color(disk_name_lbl, UI_COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(disk_name_lbl, &lv_font_montserrat_18, 0);
        lv_obj_set_pos(disk_name_lbl, content_x, 2);

        lv_obj_t *disk_label_lbl = lv_label_create(disk_card_obj);
        lv_label_set_text(disk_label_lbl, "--");
        lv_obj_set_style_text_color(disk_label_lbl, UI_COL_WARN_ACCENT, 0);
        lv_obj_set_style_text_font(disk_label_lbl, &lv_font_montserrat_16, 0);
        lv_obj_align_to(disk_label_lbl, disk_name_lbl, LV_ALIGN_OUT_RIGHT_MID, 60, 0); 

        lv_obj_t *disk_size_lbl = lv_label_create(disk_card_obj);
        lv_label_set_text(disk_size_lbl, "--");
        lv_obj_set_style_text_color(disk_size_lbl, UI_COL_ACCENT, 0);
        lv_obj_set_style_text_font(disk_size_lbl, &lv_font_montserrat_16, 0);
        lv_obj_align(disk_size_lbl, LV_ALIGN_TOP_RIGHT, 0, 4);

        lv_obj_t *disk_mnt_lbl = lv_label_create(disk_card_obj);
        lv_label_set_text(disk_mnt_lbl, "--");
        lv_obj_set_style_text_color(disk_mnt_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(disk_mnt_lbl, &lv_font_montserrat_14, 0);
        lv_obj_set_width(disk_mnt_lbl, 290);
        lv_label_set_long_mode(disk_mnt_lbl, LV_LABEL_LONG_DOT);
        lv_obj_set_pos(disk_mnt_lbl, content_x, 26);

        lv_obj_t *disk_usage_lbl_perc = lv_label_create(disk_card_obj);
        lv_label_set_text(disk_usage_lbl_perc, "0%");
        lv_obj_set_style_text_color(disk_usage_lbl_perc, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(disk_usage_lbl_perc, &lv_font_montserrat_14, 0);
        lv_obj_set_pos(disk_usage_lbl_perc, 390, 26); // привязано к строке с mount point, чтобы не съезжало при смене row_h

        lv_obj_t *disk_usage_bar = lv_bar_create(disk_card_obj);
        lv_obj_set_size(disk_usage_bar, 374, 12);
        lv_obj_set_pos(disk_usage_bar, content_x, 50);
        lv_bar_set_range(disk_usage_bar, 0, 100);
        lv_bar_set_value(disk_usage_bar, 0, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(disk_usage_bar, UI_COL_BG, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(disk_usage_bar, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_color(disk_usage_bar, UI_COL_ACCENT, LV_PART_MAIN);
        lv_obj_set_style_border_width(disk_usage_bar, 1, LV_PART_MAIN);
        lv_obj_set_style_radius(disk_usage_bar, 5, LV_PART_MAIN);
        lv_obj_set_style_bg_color(disk_usage_bar, UI_COL_ACCENT, LV_PART_INDICATOR);
        lv_obj_set_style_radius(disk_usage_bar, 5, LV_PART_INDICATOR);

        lv_obj_t *disk_rw_lbl = lv_label_create(disk_card_obj);
        lv_label_set_text(disk_rw_lbl, "R/W Rate: --");
        lv_obj_set_style_text_color(disk_rw_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(disk_rw_lbl, &lv_font_montserrat_14, 0);
        lv_obj_set_pos(disk_rw_lbl, content_x, 72);

        ui_disk.disks[i].disk_card_obj = disk_card_obj;
        ui_disk.disks[i].disk_icon = disk_icon;
        ui_disk.disks[i].disk_name_lbl = disk_name_lbl;
        ui_disk.disks[i].disk_label_lbl = disk_label_lbl;
        ui_disk.disks[i].disk_size_lbl = disk_size_lbl;
        ui_disk.disks[i].disk_mnt_lbl = disk_mnt_lbl;
        ui_disk.disks[i].disk_usage_lbl_perc = disk_usage_lbl_perc;
        ui_disk.disks[i].disk_usage_bar = disk_usage_bar;
        ui_disk.disks[i].disk_rw_lbl = disk_rw_lbl;
    }
}

void ui_update_disk_entry(uint8_t entry, const char *name, const char *label, const char *mnt, uint64_t total, uint64_t avail, uint64_t used, uint64_t r_rate, uint64_t w_rate, uint8_t usage, uint8_t rota_flag, uint8_t hotplug_flag) {
    char total_h[10];
    char avail_h[10];
    char used_h[10];
    char r_rate_h[10];
    char w_rate_h[10];

    if (!rota_flag) {
        lv_image_set_src(ui_disk.disks[entry].disk_icon, &ssd64);
    }
    if (hotplug_flag) {
        lv_image_set_src(ui_disk.disks[entry].disk_icon, &hotplug64);
    }

    if (strncmp(name, "mmcblk", 6) == 0) {
        lv_image_set_src(ui_disk.disks[entry].disk_icon, &mmc64);
    } else if (strncmp(name, "nvme", 4) == 0) {
        lv_image_set_src(ui_disk.disks[entry].disk_icon, &nvme64);
    } else if (strncmp(name, "loop", 4) == 0) {
        lv_image_set_src(ui_disk.disks[entry].disk_icon, &loop64);
    }

    format_bytes(total, total_h, sizeof(total_h));
    format_bytes(avail, avail_h, sizeof(avail_h));
    format_bytes(used, used_h, sizeof(used_h));
    format_speed(r_rate, r_rate_h, sizeof(r_rate_h));
    format_speed(w_rate, w_rate_h, sizeof(w_rate_h));

    lv_label_set_text(ui_disk.disks[entry].disk_name_lbl, name);
    lv_label_set_text(ui_disk.disks[entry].disk_label_lbl, label);
    lv_label_set_text(ui_disk.disks[entry].disk_mnt_lbl, mnt);

    lv_label_set_text_fmt(ui_disk.disks[entry].disk_size_lbl, "%s / %s", used_h, total_h);
    lv_label_set_text_fmt(ui_disk.disks[entry].disk_usage_lbl_perc, "%u%%", usage);

    lv_bar_set_value(ui_disk.disks[entry].disk_usage_bar, usage, LV_ANIM_ON);
    lv_obj_set_style_bg_color(ui_disk.disks[entry].disk_usage_bar, usage > 80 ? UI_COL_WARN_ACCENT : UI_COL_ACCENT, LV_PART_INDICATOR);

    lv_label_set_text_fmt(ui_disk.disks[entry].disk_rw_lbl, "R/W Rate: %s / %s", r_rate_h, w_rate_h);
}

void ui_update_disks(disk_info_t *disk_info) {
    for (uint8_t i = 0; i < disk_info->count; i++) {
        ui_update_disk_entry(i,
                disk_info->items[i].dev_name,
                disk_info->items[i].label,
                disk_info->items[i].mnt,
                disk_info->items[i].total,
                disk_info->items[i].avail,
                disk_info->items[i].used,
                disk_info->items[i].r_rate,
                disk_info->items[i].w_rate,
                disk_info->items[i].usage,
                disk_info->items[i].is_rota_flag,
                disk_info->items[i].is_hotplug_flag
        );
    }
}


void ui_networks_init_tab(const net_info_t *net_info) {
    ui_create_networks_entries(net_info->count);
}

void ui_create_networks_entries(uint8_t net_devices_count) {
    lv_obj_t *container = tabs[TAB_NETWORK].container;
    lv_obj_clean(container);
    memset(ui_network.entries, 0, sizeof(ui_network.entries));

    const int area_w = 460;
    const int gap_x = 4;
    const int gap_y = 8;
    const int row_h = 98;
    const int content_x = 70;

    lv_obj_set_scroll_dir(container, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(container, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(container, 4, 0);
    lv_obj_set_style_pad_row(container, 8, 0);
    lv_obj_set_scroll_dir(container, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(container, LV_SCROLLBAR_MODE_AUTO);

    for (uint8_t i = 0; i < net_devices_count; i++) {
        int x = gap_x;
        int y = gap_y + i * (row_h + gap_y);

        lv_obj_t *network_card_obj = lv_obj_create(container);
        lv_obj_set_size(network_card_obj, area_w, row_h);
        lv_obj_set_pos(network_card_obj, x, y);
        lv_obj_set_style_bg_color(network_card_obj, UI_COL_CARD_BG, 0);
        lv_obj_set_style_border_color(network_card_obj, UI_COL_CARD_BORDER, 0);
        lv_obj_set_style_border_width(network_card_obj, 1, 0);
        lv_obj_set_style_radius(network_card_obj, 10, 0);
        lv_obj_set_style_pad_hor(network_card_obj, 10, 0);
        lv_obj_set_style_pad_ver(network_card_obj, 6, 0);
        lv_obj_set_scrollbar_mode(network_card_obj, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(network_card_obj, false);

        lv_obj_t *icon = lv_image_create(network_card_obj);
        lv_image_set_src(icon, &eth64);
        lv_obj_set_pos(icon, 0, 0);

        lv_obj_t *status_dot = lv_obj_create(network_card_obj);
        lv_obj_set_size(status_dot, 10, 10);
        lv_obj_set_style_radius(status_dot, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(status_dot, UI_COL_WARN_ACCENT, 0);
        lv_obj_set_style_border_width(status_dot, 0, 0);
        lv_obj_set_pos(status_dot, content_x, 7);

        lv_obj_t *ifname_lbl = lv_label_create(network_card_obj);
        lv_obj_set_style_text_color(ifname_lbl, UI_COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(ifname_lbl, &lv_font_montserrat_18, 0);
        lv_obj_set_pos(ifname_lbl, content_x + 16, 2);
        lv_label_set_text(ifname_lbl, "--");

        lv_obj_t *mac_lbl = lv_label_create(network_card_obj);
        lv_obj_set_style_text_color(mac_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(mac_lbl, &lv_font_montserrat_14, 0);
        lv_obj_align(mac_lbl, LV_ALIGN_TOP_RIGHT, 0, 4);
        lv_label_set_text(mac_lbl, "--:--:--:--:--:--");

        lv_obj_t *ip_lbl = lv_label_create(network_card_obj);
        lv_obj_set_style_text_color(ip_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(ip_lbl, &lv_font_montserrat_16, 0);
        lv_obj_set_pos(ip_lbl, content_x, 26);
        lv_label_set_text(ip_lbl, "--.--.--.--");

        lv_obj_t *stat_lbl = lv_label_create(network_card_obj);
        lv_obj_set_style_text_color(stat_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(stat_lbl, &lv_font_montserrat_14, 0);
        lv_obj_set_pos(stat_lbl, content_x, 50);
        lv_label_set_text(stat_lbl, "RX: --   TX: --");

        lv_obj_t *speed_lbl = lv_label_create(network_card_obj);
        lv_obj_set_style_text_color(speed_lbl, UI_COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(speed_lbl, &lv_font_montserrat_14, 0);
        lv_obj_set_pos(speed_lbl, content_x, 70);
        lv_label_set_text(speed_lbl, "RX/TX Rate: --");

        ui_network.entries[i].network_card_obj = network_card_obj;
        ui_network.entries[i].icon = icon;
        ui_network.entries[i].status_dot = status_dot;
        ui_network.entries[i].ifname_lbl = ifname_lbl;
        ui_network.entries[i].mac_lbl = mac_lbl;
        ui_network.entries[i].ip_lbl = ip_lbl;
        ui_network.entries[i].stat_lbl = stat_lbl;
        ui_network.entries[i].speed_lbl = speed_lbl;
    }
}

void ui_update_network_entry(uint8_t entry, bool state, net_dev_type_t type, const char *ifname, const uint8_t mac[6], const uint8_t ipv4[4], uint64_t rx, uint64_t tx, uint64_t rx_speed, uint64_t tx_speed, const char *ssid, int8_t signal) {
    char rx_h[STR_LENGTH];
    char tx_h[STR_LENGTH];
    char rx_speed_h[STR_LENGTH];
    char tx_speed_h[STR_LENGTH];
    char mac_str[18];
    char ip_str[16];

    bin2mac(mac, mac_str, sizeof(mac_str));
    long2ip(ipv4, ip_str, sizeof(ip_str));
    format_bytes(rx, rx_h, sizeof(rx_h));
    format_bytes(tx, tx_h, sizeof(tx_h));
    format_speed(rx_speed, rx_speed_h, sizeof(rx_speed_h));
    format_speed(tx_speed, tx_speed_h, sizeof(tx_speed_h));

    if (state) lv_obj_set_style_bg_color(ui_network.entries[entry].status_dot, UI_COL_ACCENT, 0);

    if (type == NET_DEV_TYPE_WIFI) {
        if (signal == 0 || signal <= -80) {
            lv_image_set_src(ui_network.entries[entry].icon, &wifi64_10);  // слабый сигнал (-80 dBm и хуже) или нет связи
        } else if (signal <= -68) {
            lv_image_set_src(ui_network.entries[entry].icon, &wifi64_50);  // средний (-68 .. -79 dBm)
        } else if (signal <= -56) {
            lv_image_set_src(ui_network.entries[entry].icon, &wifi64_80);  // хороший (-56 .. -67 dBm)
        } else {
            lv_image_set_src(ui_network.entries[entry].icon, &wifi64_100); // отличный (-1 .. -55 dBm)
        }
        lv_obj_set_size(ui_network.entries[entry].network_card_obj, 460, 115);

        if (ui_network.entries[entry].ssid_lbl == NULL) {
            ui_network.entries[entry].ssid_lbl = lv_label_create(ui_network.entries[entry].network_card_obj);
            lv_obj_set_style_text_color(ui_network.entries[entry].ssid_lbl, UI_COL_ACCENT, 0);
            lv_obj_set_style_text_font(ui_network.entries[entry].ssid_lbl, &lv_font_montserrat_16, 0);
            lv_obj_set_pos(ui_network.entries[entry].ssid_lbl, 0, 85);
        }
        if (ssid != NULL && ssid[0] != '\0') {
            lv_label_set_text_fmt(ui_network.entries[entry].ssid_lbl, LV_SYMBOL_WIFI " SSID: %s, signal: %d dBm", ssid, signal);
        } else {
            lv_label_set_text(ui_network.entries[entry].ssid_lbl, LV_SYMBOL_WIFI " Disconnected");
        }
    } else if (type == NET_DEV_TYPE_TUN || type == NET_DEV_TYPE_TAP) {
        lv_image_set_src(ui_network.entries[entry].icon, &tunnel64);
    } else if (type == NET_DEV_TYPE_ETH) {
        lv_image_set_src(ui_network.entries[entry].icon, &eth64);
    }

    lv_label_set_text(ui_network.entries[entry].ifname_lbl, ifname);
    lv_label_set_text_fmt(ui_network.entries[entry].ip_lbl, "IP: %s", ip_str);
    lv_label_set_text_fmt(ui_network.entries[entry].mac_lbl, "MAC: %s", mac_str);
    lv_label_set_text_fmt(ui_network.entries[entry].stat_lbl, "RX: %s  TX: %s", rx_h, tx_h);
    lv_label_set_text_fmt(ui_network.entries[entry].speed_lbl, "RX/TX Rate: %s / %s", rx_speed_h, tx_speed_h);
}

void ui_update_network_devices(const net_info_t *net_info) {
    for (uint8_t i = 0; i < net_info->count; i++) {
        ui_update_network_entry(i,
                net_info->net_dev[i].state,
                net_info->net_dev[i].type,
                net_info->net_dev[i].ifname,
                net_info->net_dev[i].mac,
                net_info->net_dev[i].ipv4,
                net_info->net_dev[i].rx,
                net_info->net_dev[i].tx,
                net_info->net_dev[i].rx_speed,
                net_info->net_dev[i].tx_speed,
                net_info->net_dev[i].wifi_info.ssid,
                net_info->net_dev[i].wifi_info.signal
        );
    }
}


void ui_about_init_tab(void) {
    lv_obj_t *container = tabs[TAB_ABOUT].container;
    lv_obj_clean(container);

    const char *ascii_logo = 
        "  |  |  |  |  |  |    \n"
        "  +------------------+  \n"
        "  ==|     ESP32-S3     |==\n"
        "  ==|                  |==\n"
        "  ==| System Hardware  |==\n"
        "  ==|     Monitor      |==\n"
        "  ==|                  |==\n"
        "  ==|   by RedFern89   |==\n"
        "  +------------------+  \n"
        "  |  |  |  |  |  |    \n";


    lv_obj_t *ascii_lbl = lv_label_create(container);
    lv_label_set_text(ascii_lbl, ascii_logo);
    lv_obj_set_style_text_color(ascii_lbl, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_align(ascii_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(ascii_lbl, &monospacereg_14, 0);
    lv_obj_set_pos(ascii_lbl, 0, 30);

    lv_obj_t *hero_card = lv_obj_create(container);
    lv_obj_remove_style_all(hero_card);
    lv_obj_set_size(hero_card, 250, 225);
    lv_obj_set_pos(hero_card, 220, 10);
    lv_obj_set_style_bg_color(hero_card, UI_COL_CARD_BG, 0);
    lv_obj_set_style_bg_opa(hero_card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(hero_card, UI_COL_ACCENT, 0);
    lv_obj_set_style_border_width(hero_card, 2, 0);
    lv_obj_set_style_radius(hero_card, 8, 0);
    lv_obj_set_style_pad_all(hero_card, 10, 0);
    lv_obj_set_flex_flow(hero_card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(hero_card, 6, 0);
    lv_obj_set_style_pad_top(hero_card, 20, 0);

    lv_obj_t *title_lbl = lv_label_create(hero_card);
    lv_obj_set_width(title_lbl, LV_PCT(100));
    lv_label_set_text(title_lbl, "PROJECT INFO");
    lv_obj_set_style_text_color(title_lbl, UI_COL_ACCENT, 0);
    lv_obj_set_style_text_align(title_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(title_lbl, &lv_font_montserrat_18, 0);

    lv_obj_t *sep = lv_label_create(hero_card);
    lv_label_set_text(sep, "───────────────────────────");
    lv_obj_set_style_text_font(sep, &monospacereg_14, 0);
    lv_obj_set_style_text_color(sep, UI_COL_WARN_ACCENT, 0);

    const char *specs[] = {
        "MCU:     ESP32-S3",
        "DISPLAY: ILI9488 (+xpt2046)",
        "PROTO:   USB TLV 1k/115200",
        "UI LIB:  LVGL v----",
        "FW VER:  v----",
        "GIT: Redfern89/ESP32-SysMon"
    };

    const char *version = esp_app_get_description()->version;
    const uint8_t specs_size = sizeof(specs) / sizeof(specs[0]);

    for (int i = 0; i < specs_size; i++) {
        lv_obj_t *specs_lbl = lv_label_create(hero_card);
        lv_label_set_text(specs_lbl, specs[i]);
        lv_obj_set_style_text_color(specs_lbl, i < 5 ? UI_COL_TEXT_MAIN : UI_COL_WARN_ACCENT, 0);
        lv_obj_set_style_text_font(specs_lbl, &monospacereg_14, 0);

        if (i == 3) lv_label_set_text_fmt(specs_lbl, "UI LIB:  LVGL v%d.%d.%d", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
        if (i == 4) lv_label_set_text_fmt(specs_lbl, "FW VER:  v%s", version);
    }
}