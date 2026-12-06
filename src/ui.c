#include "ui.h"

static tab_btn_t tabs[] = {
	{ .text = "MAIN INFO",     .w = 140,  .h = 35, .active = false },
	{ .text = "CPU",           .w = 90,   .h = 35, .active = true  },
	{ .text = "RAM",           .w = 90,   .h = 35, .active = false },
	{ .text = "TEMPERATURE",   .w = 175,  .h = 35, .active = false },
	{ .text = "DISKS",         .w = 100,  .h = 35, .active = false },
	{ .text = "NETWORK",       .w = 140,  .h = 35, .active = false }
	//{ .text = "DMI INFO",      .w = 140,  .h = 35, .active = false },
};
#define TABS_COUNT (sizeof(tabs) / sizeof(tabs[0]))

static ui_global_t ui_global;
static ui_main_info_t ui_main_info;
static ui_cpu_t ui_cpu;
static ui_ram_t ui_ram;
static ui_temp_t ui_temp;
static ui_disk_t ui_disk;
static ui_network_t ui_network;

void ui_create_offline_tabs_content(void) {
	for (uint8_t i = 0; i < TABS_COUNT; i++) {
		lv_obj_clean(tabs[i].container);

		lv_obj_set_layout(tabs[i].container, LV_LAYOUT_NONE);
		lv_obj_remove_local_style_prop(tabs[i].container, LV_STYLE_FLEX_FLOW, 0);
		lv_obj_remove_local_style_prop(tabs[i].container, LV_STYLE_FLEX_MAIN_PLACE, 0);
		lv_obj_remove_local_style_prop(tabs[i].container, LV_STYLE_FLEX_CROSS_PLACE, 0);
		lv_obj_remove_local_style_prop(tabs[i].container, LV_STYLE_FLEX_TRACK_PLACE, 0);

		lv_obj_t *offline_box = lv_obj_create(tabs[i].container);
		lv_obj_set_style_bg_opa(offline_box, LV_OPA_TRANSP, 0);
		lv_obj_set_style_border_color(offline_box, COL_TEXT_GREEN, 0);
		lv_obj_set_style_border_width(offline_box, 1, 0);
		lv_obj_set_style_radius(offline_box, 5, 0);
		lv_obj_set_scrollbar_mode(offline_box, LV_SCROLLBAR_MODE_OFF);
		lv_obj_set_scrollable(offline_box, false);
		lv_obj_set_size(offline_box, 470, 240);
		lv_obj_center(offline_box);

		lv_obj_t *offline_label = lv_label_create(offline_box);
		lv_label_set_text(offline_label, "WAITING FOR DATA ...");
		lv_obj_set_style_text_color(offline_label, COL_TEXT_RED, 0);
		lv_obj_set_style_text_font(offline_label, &lv_font_montserrat_18, 0);
		lv_obj_center(offline_label);
	}
}

void ui_create_header(lv_obj_t *parent) {
	ui_global.header_lbl = lv_label_create(parent);
	lv_label_set_text(ui_global.header_lbl, "OFFLINE");
	lv_obj_set_style_text_color(ui_global.header_lbl, COL_TEXT_RED, 0);
	lv_obj_set_style_text_font(ui_global.header_lbl, &lv_font_unscii_16, 0);
	lv_obj_set_pos(ui_global.header_lbl, 15, 7);

	ui_global.status_lbl = lv_label_create(parent);
	lv_label_set_text(ui_global.status_lbl, "WAITING USB...");
	lv_obj_set_style_text_color(ui_global.status_lbl, COL_TEXT_MUTED, 0);
	lv_obj_set_style_text_font(ui_global.status_lbl, &lv_font_montserrat_18, 0);
	lv_obj_align(ui_global.status_lbl, LV_ALIGN_TOP_RIGHT, -20, 7);

	ui_global.status_dot = lv_obj_create(parent);
	lv_obj_set_size(ui_global.status_dot, 10, 10);
	lv_obj_set_style_radius(ui_global.status_dot, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(ui_global.status_dot, COL_WARN_ACCENT, 0);
	lv_obj_set_style_border_width(ui_global.status_dot, 0, 0);
	lv_obj_align_to(ui_global.status_dot, ui_global.status_lbl, LV_ALIGN_OUT_LEFT_MID, -8, -1);
}

void ui_update_user_host(const char *user, const char *host) {
	lv_label_set_text_fmt(ui_global.header_lbl, "%s@%s", user, host);
}

void ui_set_offline(void) {
	lv_label_set_text(ui_global.header_lbl, "OFFLINE");
	lv_label_set_text(ui_global.status_lbl, "WAITING USB...");
	lv_obj_set_style_text_color(ui_global.status_lbl, COL_TEXT_MUTED, 0);
	lv_obj_set_style_bg_color(ui_global.status_dot, COL_WARN_ACCENT, 0);
	lv_obj_align_to(ui_global.status_dot, ui_global.status_lbl, LV_ALIGN_OUT_LEFT_MID, -8, -1);
}

void ui_set_online(const char *port) {
	lv_label_set_text(ui_global.header_lbl, "ONLINE");
	lv_label_set_text(ui_global.status_lbl, port);
	lv_obj_set_style_text_color(ui_global.status_lbl, COL_TEXT_MAIN, 0);
	lv_obj_set_style_bg_color(ui_global.status_dot, COL_TEXT_GREEN, 0);
	lv_obj_align_to(ui_global.status_dot, ui_global.status_lbl, LV_ALIGN_OUT_LEFT_MID, -8, -1);
}

static void draw_skew_cb(lv_event_t * e) {
	lv_obj_t * obj = lv_event_get_target(e);
	lv_layer_t * layer = lv_event_get_layer(e);

	lv_area_t c;
	lv_obj_get_coords(obj, &c);

	// 1. Заливка параллелограмма наклонными линиями (всего w - skew линий!)
	if (lv_obj_has_state(obj, LV_STATE_CHECKED) || lv_obj_has_state(obj, LV_STATE_PRESSED)) {
		lv_draw_line_dsc_t fill_line;
		lv_draw_line_dsc_init(&fill_line);
		fill_line.color = lv_color_hex(0x28FF52);
		fill_line.width = 2; // С запасом в 2px, чтобы точно не было щелей

		int32_t top_w = lv_area_get_width(&c) - SKEW_PX;
		for (int32_t x = 0; x <= top_w; x++) {
			fill_line.p1.x = c.x1 + SKEW_PX + x;
			fill_line.p1.y = c.y1;
			fill_line.p2.x = c.x1 + x;
			fill_line.p2.y = c.y2;
			lv_draw_line(layer, &fill_line);
		}
	}

	// 2. Контур параллелограмма
	lv_point_precise_t pts[5] = {
		{c.x1 + SKEW_PX, c.y1},
		{c.x2,        c.y1},
		{c.x2 - SKEW_PX, c.y2},
		{c.x1,        c.y2},
		{c.x1 + SKEW_PX, c.y1}
	};

	lv_draw_line_dsc_t dsc;
	lv_draw_line_dsc_init(&dsc);
	dsc.color = lv_color_hex(0x28FF52);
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
	lv_obj_set_style_text_color(*btn_label, lv_color_hex(0x00FF00), 0);
	lv_obj_set_style_text_font(*btn_label, &lv_font_montserrat_16, 0);
	lv_obj_center(*btn_label);
}

static void select_tab(int active_idx) {
	lv_tileview_set_tile_by_index(ui_global.tabs_tileview, active_idx, 0, LV_ANIM_ON);
	for (int i = 0; i < TABS_COUNT; i++) {
		if (i == active_idx) {
			tabs[i].active = true;
			lv_obj_add_state(tabs[i].btn, LV_STATE_CHECKED);
			lv_obj_set_style_text_color(tabs[i].lbl, lv_color_hex(0x050814), 0); // Тёмный текст
		} else {
			tabs[i].active = false;
			lv_obj_remove_state(tabs[i].btn, LV_STATE_CHECKED);
			lv_obj_set_style_text_color(tabs[i].lbl, lv_color_hex(0x00FF00), 0); // Зелёный текст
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
		x_pos += (tabs[i].w - SKEW_PX);
	}
	select_tab(DEFAULT_TAB);
}

void ui_create_main_info_key_vals(uint8_t entry, uint8_t count) {
    lv_obj_t *card = ui_main_info.info_entries[entry].info_card_obj;
    //lv_obj_clean(card); // Очищаем старые строки, не ломая стили самой карточки!

    for (uint8_t i = 0; i < count; i++) {
        // Создаем прозрачную строку-контейнер для пары KEY + VAL
        lv_obj_t *row = lv_obj_create(card);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW); // Внутри строки элементы идут в ряд!
        lv_obj_set_style_pad_column(row, 8, 0);      // Отступ между KEY и VAL

        // 1. Ключ слева (фиксированная ширина 110px)
        ui_main_info.info_entries[entry].key_val_entries[i].key_lbl = lv_label_create(row);
        lv_obj_set_width(ui_main_info.info_entries[entry].key_val_entries[i].key_lbl, 110);
        lv_obj_set_style_text_color(ui_main_info.info_entries[entry].key_val_entries[i].key_lbl, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(ui_main_info.info_entries[entry].key_val_entries[i].key_lbl, &lv_font_montserrat_16, 0);
        lv_label_set_text(ui_main_info.info_entries[entry].key_val_entries[i].key_lbl, "--");
        //ui_main_info.info_entries[entry].key_val_entries[i].key_lbl = k_lbl;

        // 2. Значение справа (автоматически встанет сразу после 110px + 8px!)
        ui_main_info.info_entries[entry].key_val_entries[i].val_lbl = lv_label_create(row);
        lv_obj_set_flex_grow(ui_main_info.info_entries[entry].key_val_entries[i].val_lbl, 1); // Занимает всё оставшееся место справа
		lv_obj_set_style_text_color(ui_main_info.info_entries[entry].key_val_entries[i].val_lbl, COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(ui_main_info.info_entries[entry].key_val_entries[i].val_lbl, &lv_font_montserrat_16, 0);
        lv_label_set_text(ui_main_info.info_entries[entry].key_val_entries[i].val_lbl, "--");
        //ui_main_info.info_entries[entry].key_val_entries[i].val_lbl = v_lbl;
    }
}

void ui_create_main_info_cards(uint8_t count) {
    lv_obj_t *parent = tabs[TAB_MAIN_INFO].container;
    lv_obj_clean(parent);

    // Настраиваем родительский контейнер вкладки, чтобы карточки шли столбиком
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 8, 0);
    lv_obj_set_style_pad_row(parent, 8, 0); // Зазор между карточками

    ui_main_info.count = count;
    for (uint8_t i = 0; i < count; i++) {
        lv_obj_t *card = lv_obj_create(parent);
        lv_obj_remove_style_all(card);
        lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_style_bg_color(card, COL_CARD, 0);
        lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(card, COL_BORDER, 0);
        lv_obj_set_style_border_width(card, 1, 0);
        lv_obj_set_style_radius(card, 8, 0);
        lv_obj_set_style_pad_all(card, 10, 0);
        lv_obj_set_scrollbar_mode(card, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_scrollable(card, false);
        
        lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(card, 6, 0);

		ui_main_info.info_entries[i].info_title_lbl = lv_label_create(card);
		lv_label_set_text(ui_main_info.info_entries[i].info_title_lbl, "---");
		lv_obj_set_width(ui_main_info.info_entries[i].info_title_lbl, lv_pct(100));
		lv_obj_set_style_text_color(ui_main_info.info_entries[i].info_title_lbl, lv_color_hex(0x28FF52), 0);
		lv_obj_set_style_text_font(ui_main_info.info_entries[i].info_title_lbl, &lv_font_montserrat_18, 0);
		lv_obj_set_style_text_letter_space(ui_main_info.info_entries[i].info_title_lbl, 1, 0);
		lv_obj_set_style_border_color(ui_main_info.info_entries[i].info_title_lbl, COL_BORDER, 0);
		lv_obj_set_style_border_side(ui_main_info.info_entries[i].info_title_lbl, LV_BORDER_SIDE_BOTTOM, 0);
		lv_obj_set_style_border_width(ui_main_info.info_entries[i].info_title_lbl, 1, 0);
		lv_obj_set_style_pad_bottom(ui_main_info.info_entries[i].info_title_lbl, 4, 0);

        ui_main_info.info_entries[i].info_card_obj = card;
    }
}

void ui_update_main_info_tile(uint8_t entry, const char *title) {
	if (!ui_main_info.info_entries[entry].info_title_lbl) return;

	lv_label_set_text(ui_main_info.info_entries[entry].info_title_lbl, title);
}

void ui_update_main_info_key_val(uint8_t entry, uint8_t row, const char *key, const char *val) {
	if (!ui_main_info.info_entries[entry].key_val_entries[row].key_lbl) return;
	if (!ui_main_info.info_entries[entry].key_val_entries[row].val_lbl) return;

	lv_label_set_text_fmt(ui_main_info.info_entries[entry].key_val_entries[row].key_lbl, "%s:", key);
	lv_label_set_text(ui_main_info.info_entries[entry].key_val_entries[row].val_lbl, val);
}

void ui_tab_main_info_init(uint8_t count) {
	memset(ui_main_info.info_entries, 0, sizeof(ui_main_info.info_entries));
    lv_obj_clean(tabs[TAB_MAIN_INFO].container);
	
    lv_obj_set_flex_flow(tabs[TAB_MAIN_INFO].container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(tabs[TAB_MAIN_INFO].container, 8, 0);
    lv_obj_set_style_pad_row(tabs[TAB_MAIN_INFO].container, 8, 0);

	ui_create_main_info_cards(count);
}


void ui_tab_cpu_init(const char *cpu_name, uint8_t cores_count) {
	lv_obj_clean(tabs[TAB_CPU].container);
	ui_create_cpu_chart(tabs[TAB_CPU].container, cpu_name);

	ui_cpu.cores_load_grid  = lv_obj_create(tabs[TAB_CPU].container);
	lv_obj_set_size(ui_cpu.cores_load_grid, 480, 105);
	lv_obj_set_pos(ui_cpu.cores_load_grid, 0, 0);
	lv_obj_set_style_bg_opa(ui_cpu.cores_load_grid, LV_OPA_TRANSP, 0); // Прозрачный фон
	lv_obj_set_style_border_width(ui_cpu.cores_load_grid, 0, 0);
	lv_obj_set_style_pad_all(ui_cpu.cores_load_grid, 0, 0);
	lv_obj_set_style_pad_right(ui_cpu.cores_load_grid, 8, 0); // Небольшой отступ справа под скроллбар

	ui_create_cpu_cores_grid(ui_cpu.cores_load_grid, cores_count);
}

void ui_tab_ram_init(void) {
	lv_obj_clean(tabs[TAB_RAM].container);

	ui_ram.ram_stats = lv_obj_create(tabs[TAB_RAM].container);
	lv_obj_set_size(ui_ram.ram_stats, 480, 105);
	lv_obj_set_pos(ui_ram.ram_stats, 0, 0);
	lv_obj_set_style_bg_opa(ui_ram.ram_stats, LV_OPA_TRANSP, 0);
	lv_obj_set_style_border_width(ui_ram.ram_stats, 0, 0);
	lv_obj_set_style_pad_all(ui_ram.ram_stats, 10, 0); // Ровные отступы по краям
	lv_obj_set_scrollbar_mode(ui_ram.ram_stats, LV_SCROLLBAR_MODE_OFF);
	lv_obj_set_scrollable(ui_ram.ram_stats, false);

	// 1. Иконка чипа слева (64x64)
	lv_obj_t *ram_icon = lv_image_create(ui_ram.ram_stats);
	lv_image_set_src(ram_icon, &chip64);
	lv_obj_align(ram_icon, LV_ALIGN_LEFT_MID, 0, 0);

	// Координата X начала правой части (64px иконка + 16px отступ = 80px)
	const int right_x = 80;
	const int right_w = 375;

	// 2. Три метки в ряд (Used / Free / Avail)
	ui_ram.lbl_used = lv_label_create(ui_ram.ram_stats);
	lv_label_set_text(ui_ram.lbl_used, "Total: 0.0 GB");
	lv_obj_set_style_text_color(ui_ram.lbl_used, lv_color_hex(0x28FF52), 0);
	lv_obj_set_style_text_font(ui_ram.lbl_used, &lv_font_montserrat_16, 0);
	lv_obj_set_pos(ui_ram.lbl_used, right_x, 12);

	ui_ram.lbl_free = lv_label_create(ui_ram.ram_stats);
	lv_label_set_text(ui_ram.lbl_free, "Free: 0.0 GB");
	lv_obj_set_style_text_color(ui_ram.lbl_free, COL_TEXT_MAIN, 0);
	lv_obj_set_style_text_font(ui_ram.lbl_free, &lv_font_montserrat_16, 0);
	lv_obj_set_pos(ui_ram.lbl_free, right_x + 130, 12);

	ui_ram.lbl_avail = lv_label_create(ui_ram.ram_stats);
	lv_label_set_text(ui_ram.lbl_avail, "Avail: 0.0 GB");
	lv_obj_set_style_text_color(ui_ram.lbl_avail, COL_TEXT_MUTED, 0);
	lv_obj_set_style_text_font(ui_ram.lbl_avail, &lv_font_montserrat_16, 0);
	lv_obj_set_pos(ui_ram.lbl_avail, right_x + 255, 12);

	// 3. Индикатор прогресса (lv_bar) под метками
	ui_ram.ram_bar = lv_bar_create(ui_ram.ram_stats);
	lv_obj_set_size(ui_ram.ram_bar, right_w, 18);
	lv_obj_set_pos(ui_ram.ram_bar, right_x, 46);
	lv_bar_set_range(ui_ram.ram_bar, 0, 100);
	lv_bar_set_value(ui_ram.ram_bar, 0, LV_ANIM_OFF);

	// Стили прогресс-бара в твоей киберпанк-теме
	lv_obj_set_style_bg_color(ui_ram.ram_bar, lv_color_hex(0x21262D), LV_PART_MAIN);
	lv_obj_set_style_border_color(ui_ram.ram_bar, lv_color_hex(0x28FF52), LV_PART_MAIN);
	lv_obj_set_style_border_width(ui_ram.ram_bar, 1, LV_PART_MAIN);
	lv_obj_set_style_radius(ui_ram.ram_bar, 4, LV_PART_MAIN);

	lv_obj_set_style_bg_color(ui_ram.ram_bar, lv_color_hex(0x28FF52), LV_PART_INDICATOR);
	lv_obj_set_style_radius(ui_ram.ram_bar, 4, LV_PART_INDICATOR);

	ui_create_ram_chart(tabs[TAB_RAM].container);
}


void ui_create_cpu_chart(lv_obj_t *parent, const char *cpu_name) {
	ui_cpu.cpu_chart = lv_chart_create(parent);
	lv_obj_set_size(ui_cpu.cpu_chart, 475, 135);
	lv_obj_set_pos(ui_cpu.cpu_chart, 2, 110);

	lv_obj_set_style_bg_color(ui_cpu.cpu_chart, COL_BG, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(ui_cpu.cpu_chart, LV_OPA_COVER, LV_PART_MAIN);

	lv_chart_set_type(ui_cpu.cpu_chart, LV_CHART_TYPE_BAR);
	lv_chart_set_update_mode(ui_cpu.cpu_chart, LV_CHART_UPDATE_MODE_SHIFT);
	lv_chart_set_point_count(ui_cpu.cpu_chart, 135);
	lv_chart_set_range(ui_cpu.cpu_chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
	//lv_obj_set_style_pad_column(ui_cpu.cpu_chart, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_column(ui_cpu.cpu_chart, -2, LV_PART_MAIN);
	lv_obj_set_style_pad_all(ui_cpu.cpu_chart, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_bottom(ui_cpu.cpu_chart, -2, LV_PART_MAIN);
	ui_cpu.cpu_ser = lv_chart_add_series(ui_cpu.cpu_chart, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
	lv_chart_set_all_value(ui_cpu.cpu_chart, ui_cpu.cpu_ser, 0);
	//lv_chart_set_div_line_count(ui_cpu.cpu_chart, 0, 0);
	lv_obj_set_style_border_color(ui_cpu.cpu_chart, COL_BORDER, 0);

	ui_cpu.cpu_utilization_lbl = lv_label_create(ui_cpu.cpu_chart);
	lv_obj_align(ui_cpu.cpu_utilization_lbl, LV_ALIGN_TOP_LEFT, 2, 2);
	lv_label_set_text(ui_cpu.cpu_utilization_lbl, "CPU utilization: --%");
	lv_obj_set_style_text_color(ui_cpu.cpu_utilization_lbl, COL_TEXT_RED, 0);
	lv_obj_set_style_text_font(ui_cpu.cpu_utilization_lbl, &lv_font_unscii_16, 0);

	lv_obj_t *lbl_cpu_name = lv_label_create(ui_cpu.cpu_chart);
	lv_obj_align(lbl_cpu_name, LV_ALIGN_TOP_LEFT, 2, 23);
	lv_label_set_text(lbl_cpu_name, cpu_name);
	lv_obj_set_style_text_color(lbl_cpu_name, COL_TEXT_GREEN, 0);
	lv_obj_set_style_text_font(lbl_cpu_name, &lv_font_montserrat_16, 0);

	lv_obj_set_style_line_dash_width(ui_cpu.cpu_chart, 4, LV_PART_MAIN);
	lv_obj_set_style_line_dash_gap(ui_cpu.cpu_chart, 4, LV_PART_MAIN);
}

void ui_create_cpu_cores_grid(lv_obj_t *parent, uint8_t count) {
	ui_cpu.cores_count = count;
	
	// 2. Дальше в цикле кладем строки ядер НЕ в parent, а в scroll_box!
	int cols = (count > 4) ? 2 : 1;
	const int area_w = 460; // 392 минус 8px под скроллбар
	const int gap_x = 10;
	const int gap_y = 6;
	const int row_h = 48;   // Фиксированная удобная высота строки (влезет ровно 4 ряда = 8 ядер!)

	int col_w = (area_w - gap_x * (cols - 1)) / cols;

	for (uint8_t i = 0; i < count; i++) {
		int col = i % cols;
		int row = i / cols;

		int x = col * (col_w + gap_x);
		int y = row * (row_h + gap_y);

		// Внимание: родитель теперь scroll_box!
		lv_obj_t *row_cont = lv_obj_create(parent);
		lv_obj_set_size(row_cont, col_w, row_h);
		lv_obj_set_pos(row_cont, x, y);
		lv_obj_set_style_bg_color(row_cont, COL_CARD, 0);
		lv_obj_set_style_border_color(row_cont, COL_BORDER, 0);
		lv_obj_set_style_border_width(row_cont, 1, 0);
		lv_obj_set_style_radius(row_cont, 8, 0);
		lv_obj_set_style_pad_hor(row_cont, 8, 0);
		lv_obj_set_style_pad_ver(row_cont, 2, 0);
		lv_obj_set_scrollbar_mode(row_cont, LV_SCROLLBAR_MODE_OFF);
		//lv_obj_remove_flag(row_cont, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_scrollable(row_cont, false);

		// 1. Номер ядра слева ("C0")
		lv_obj_t *lbl_name = lv_label_create(row_cont);
		lv_label_set_text_fmt(lbl_name, "C%u", i+1);
		lv_obj_set_style_text_color(lbl_name, COL_TEXT_MAIN, 0);
		lv_obj_set_style_text_font(lbl_name, &lv_font_montserrat_16, 0);
		lv_obj_align(lbl_name, LV_ALIGN_TOP_LEFT, 0, 0);

		// 2. Проценты справа ("100%")
		lv_obj_t *lbl_pct = lv_label_create(row_cont);
		lv_label_set_text(lbl_pct, "0%");
		lv_obj_set_style_text_color(lbl_pct, COL_TEXT_MAIN, 0);
		lv_obj_set_style_text_font(lbl_pct, &lv_font_montserrat_16, 0);
		lv_obj_align(lbl_pct, LV_ALIGN_TOP_RIGHT, 0, 0);

		// 3. Прогресс-бар посередине между текстом и процентами
		int bar_w = col_w - 95; // Место под "C15" слева и "100%" справа
		int bar_h = (row_h > 24) ? 12 : 8;

		lv_obj_t *bar = lv_bar_create(row_cont);
		lv_obj_set_size(bar, bar_w, bar_h);
		lv_obj_align(bar, LV_ALIGN_TOP_LEFT, 34, 4);
		lv_bar_set_range(bar, 0, 100);
		lv_bar_set_value(bar, 0, LV_ANIM_OFF);
		lv_obj_set_style_bg_color(bar, lv_color_hex(0x21262D), LV_PART_MAIN);
		lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
		lv_obj_set_style_border_color(bar, lv_color_hex(0x28FF52), LV_PART_MAIN);
		lv_obj_set_style_border_width(bar, 1, LV_PART_MAIN);
		lv_obj_set_style_radius(bar, 5, LV_PART_MAIN);
		lv_obj_set_style_bg_color(bar, lv_color_hex(0x28FF52), LV_PART_INDICATOR);
		lv_obj_set_style_radius(bar, 5, LV_PART_INDICATOR);

		lv_obj_t *lbl_clock = lv_label_create(row_cont);
		lv_label_set_text(lbl_clock, "0%");
		lv_obj_set_style_text_color(lbl_clock, COL_TEXT_MUTED, 0);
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
	lv_obj_set_style_bg_color(ui_cpu.cpu_cores[core].core_load_bar, usage > 80 ? COL_WARN_ACCENT : COL_CPU_ACCENT, LV_PART_INDICATOR);
}

void ui_update_cpu_usage(uint8_t total_usage) {
	lv_chart_set_next_value(ui_cpu.cpu_chart, ui_cpu.cpu_ser, total_usage);
	lv_label_set_text_fmt(ui_cpu.cpu_utilization_lbl, "CPU Utilization: %u%%", total_usage);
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

	lv_obj_set_style_bg_color(ui_ram.ram_chart, COL_BG, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(ui_ram.ram_chart, LV_OPA_COVER, LV_PART_MAIN);

	lv_chart_set_type(ui_ram.ram_chart, LV_CHART_TYPE_BAR);
	lv_chart_set_update_mode(ui_ram.ram_chart, LV_CHART_UPDATE_MODE_SHIFT);
	lv_chart_set_point_count(ui_ram.ram_chart, 135);
	lv_chart_set_range(ui_ram.ram_chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
	//lv_obj_set_style_pad_column(ui_ram.ram_chart, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_column(ui_ram.ram_chart, -2, LV_PART_MAIN);
	lv_obj_set_style_pad_all(ui_ram.ram_chart, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_bottom(ui_ram.ram_chart, -2, LV_PART_MAIN);
	ui_ram.ram_ser = lv_chart_add_series(ui_ram.ram_chart, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
	lv_chart_set_all_value(ui_ram.ram_chart, ui_ram.ram_ser, 0);
	//lv_chart_set_div_line_count(ui_ram.ram_chart, 0, 0);
	lv_obj_set_style_border_color(ui_ram.ram_chart, COL_BORDER, 0);

	ui_ram.ram_utilization_lbl = lv_label_create(ui_ram.ram_chart);
	lv_obj_align(ui_ram.ram_utilization_lbl, LV_ALIGN_TOP_LEFT, 2, 2);
	lv_label_set_text(ui_ram.ram_utilization_lbl, "Memory utilization: --%");
	lv_obj_set_style_text_color(ui_ram.ram_utilization_lbl, COL_TEXT_RED, 0);
	lv_obj_set_style_text_font(ui_ram.ram_utilization_lbl, &lv_font_unscii_16, 0);
	lv_obj_set_style_line_dash_width(ui_ram.ram_chart, 4, LV_PART_MAIN);
	lv_obj_set_style_line_dash_gap(ui_ram.ram_chart, 4, LV_PART_MAIN);
}

void ui_update_ram_stats(uint64_t total, uint64_t free, uint64_t avail, uint8_t usage) {
	char total_h[STR_LENGTH];
	char free_h[STR_LENGTH];
	char avail_h[STR_LENGTH];

	format_bytes(total, total_h, sizeof(total_h));
	format_bytes(free, free_h, sizeof(free_h));
	format_bytes(avail, avail_h, sizeof(avail_h));

	lv_label_set_text_fmt(ui_ram.lbl_used, "Total: %s", total_h);
	lv_label_set_text_fmt(ui_ram.lbl_free, "Free: %s", free_h);
	lv_label_set_text_fmt(ui_ram.lbl_avail, "Avail: %s", avail_h);
	lv_label_set_text_fmt(ui_ram.ram_utilization_lbl, "Memory utilization: %u%%", usage);

	lv_bar_set_value(ui_ram.ram_bar, usage, LV_ANIM_ON);
	lv_obj_set_style_bg_color(ui_ram.ram_bar, usage > 80 ? COL_WARN_ACCENT : COL_CPU_ACCENT, LV_PART_INDICATOR);

	lv_chart_set_next_value(ui_ram.ram_chart, ui_ram.ram_ser, usage);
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
	int32_t row_w = 470; // 480 экран - 2*5 отступы по бокам

	for (uint8_t i = 0; i < count; i++) {
		lv_obj_t *entry_obj = lv_obj_create(parent);

		// 1. Карточка: строка (иконка слева + колонка данных справа), прижато к верху
		lv_obj_set_size(entry_obj, row_w, LV_SIZE_CONTENT);
		lv_obj_set_flex_flow(entry_obj, LV_FLEX_FLOW_ROW);
		lv_obj_set_flex_align(entry_obj, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
		lv_obj_set_style_pad_column(entry_obj, 12, 0);

		lv_obj_set_style_bg_color(entry_obj, COL_CARD, 0);
		lv_obj_set_style_border_color(entry_obj, COL_BORDER, 0);
		lv_obj_set_style_border_width(entry_obj, 1, 0);
		lv_obj_set_style_radius(entry_obj, 10, 0);
		lv_obj_set_style_pad_hor(entry_obj, 10, 0);
		lv_obj_set_style_pad_ver(entry_obj, 10, 0);
		lv_obj_set_scrollbar_mode(entry_obj, LV_SCROLLBAR_MODE_OFF);
		lv_obj_set_scrollable(entry_obj, false);

		// 2. Высокая иконка слева (64 x 135)
		ui_temp.temp_entries[i].sensor_icon = lv_image_create(entry_obj);
		lv_image_set_src(ui_temp.temp_entries[i].sensor_icon, &temp64);

		// 3. Правая колонка с данными
		lv_obj_t *right_col = lv_obj_create(entry_obj);
		lv_obj_remove_style_all(right_col);
		lv_obj_set_height(right_col, LV_SIZE_CONTENT);
		lv_obj_set_flex_grow(right_col, 1);
		lv_obj_set_flex_flow(right_col, LV_FLEX_FLOW_COLUMN);
		lv_obj_set_style_pad_row(right_col, 6, 0);

		// 4. Акцентный заголовок чипа с тонкой нижней границей-разделителем
		ui_temp.temp_entries[i].sensor_name = lv_label_create(right_col);
		lv_label_set_text(ui_temp.temp_entries[i].sensor_name, "---");
		lv_obj_set_width(ui_temp.temp_entries[i].sensor_name, lv_pct(100));
		lv_obj_set_style_text_color(ui_temp.temp_entries[i].sensor_name, lv_color_hex(0x28FF52), 0);
		lv_obj_set_style_text_font(ui_temp.temp_entries[i].sensor_name, &lv_font_montserrat_18, 0);
		lv_obj_set_style_text_letter_space(ui_temp.temp_entries[i].sensor_name, 1, 0);
		lv_obj_set_style_border_color(ui_temp.temp_entries[i].sensor_name, COL_BORDER, 0);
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
		// 1. Строка датчика
		lv_obj_t *row = lv_obj_create(parent_entry);
		lv_obj_remove_style_all(row);
		lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
		lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
		lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
		lv_obj_set_style_pad_column(row, 8, 0);

		// 2. Название датчика слева (чуть приглушенный цвет, чтобы не спорил с температурой)
		ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl = lv_label_create(row);
		lv_label_set_text(ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl, "Package id 0");
		lv_label_set_long_mode(ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl, LV_LABEL_LONG_DOT);
		lv_obj_set_width(ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl, 118);
		lv_obj_set_style_text_color(ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl, lv_color_hex(0x8B949E), 0);
		lv_obj_set_style_text_font(ui_temp.temp_entries[entry].temp_values[i].sensor_name_lbl, &lv_font_montserrat_16, 0);

		// 3. Аккуратный прогресс-бар посередине
		ui_temp.temp_entries[entry].temp_values[i].temp_bar = lv_bar_create(row);
		lv_obj_set_height(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 10);
		lv_obj_set_flex_grow(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 1);
		lv_bar_set_range(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 0, 100);
		lv_bar_set_value(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 45, LV_ANIM_OFF);
		lv_obj_set_style_bg_color(ui_temp.temp_entries[entry].temp_values[i].temp_bar, lv_color_hex(0x21262D), LV_PART_MAIN);
		lv_obj_set_style_bg_opa(ui_temp.temp_entries[entry].temp_values[i].temp_bar, LV_OPA_COVER, LV_PART_MAIN);
		lv_obj_set_style_border_color(ui_temp.temp_entries[entry].temp_values[i].temp_bar, lv_color_hex(0x28FF52), LV_PART_MAIN);
		lv_obj_set_style_border_width(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 1, LV_PART_MAIN);
		lv_obj_set_style_radius(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 5, LV_PART_MAIN);
		lv_obj_set_style_bg_color(ui_temp.temp_entries[entry].temp_values[i].temp_bar, lv_color_hex(0x28FF52), LV_PART_INDICATOR);
		lv_obj_set_style_radius(ui_temp.temp_entries[entry].temp_values[i].temp_bar, 5, LV_PART_INDICATOR);

		// 4. Яркое значение температуры справа
		ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl = lv_label_create(row);
		lv_label_set_text(ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl, "40.0 °C");
		lv_obj_set_width(ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl, 68);
		lv_obj_set_style_text_align(ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl, LV_TEXT_ALIGN_RIGHT, 0);
		lv_obj_set_style_text_color(ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl, COL_TEXT_MAIN, 0);
		lv_obj_set_style_text_font(ui_temp.temp_entries[entry].temp_values[i].temp_value_lbl, &lv_font_montserrat_16, 0);
	}
}

void ui_update_temperature_entry(uint8_t entry, const char *name) {
	lv_label_set_text(ui_temp.temp_entries[entry].sensor_name, name); 
}

void ui_update_temperature_entry_values(uint8_t entry, uint8_t val_entry, uint32_t temp_max, uint32_t temp_input, uint8_t temp_value, const char *temp_label) {
	char temp_h[STR_LENGTH];
	snprintf(temp_h, sizeof(temp_h), "%.1f °C", temp_input / 1000.0F);

	lv_label_set_text(ui_temp.temp_entries[entry].temp_values[val_entry].sensor_name_lbl, temp_label);
	lv_label_set_text(ui_temp.temp_entries[entry].temp_values[val_entry].temp_value_lbl, temp_h);
	lv_bar_set_value(ui_temp.temp_entries[entry].temp_values[val_entry].temp_bar, temp_value, LV_ANIM_ON);
	lv_obj_set_style_bg_color(ui_temp.temp_entries[entry].temp_values[val_entry].temp_bar, temp_value > 80 ? COL_WARN_ACCENT : COL_CPU_ACCENT, LV_PART_INDICATOR);
}



void ui_create_disks_entries(uint8_t disks_count) {
	memset(ui_disk.disks, 0, sizeof(ui_disk.disks));
	lv_obj_clean(tabs[TAB_DISKS].container);

	const int area_w = 460;
	const int gap_x = 4;
	const int gap_y = 8;
	const int row_h = 84;
	const int content_x = 64; // отступ справа от иконки hdd64 (64px + 10px)

	// Если дисков много (больше 3), разрешаем вертикальный скролл на tile3
	//lv_obj_set_scroll_dir(tile_disks, LV_DIR_VER);
	//lv_obj_set_scrollbar_mode(tile_disks, LV_SCROLLBAR_MODE_AUTO);

	ui_disk.count = disks_count;

	for (uint8_t i = 0; i < disks_count; i++) {
		int x = gap_x;
		int y = gap_y + i * (row_h + gap_y);

		// Карточка диска
		ui_disk.disks[i].disk_card_obj = lv_obj_create(tabs[TAB_DISKS].container);
		lv_obj_set_size(ui_disk.disks[i].disk_card_obj, area_w, row_h);
		lv_obj_set_pos(ui_disk.disks[i].disk_card_obj, x, y);
		lv_obj_set_style_bg_color(ui_disk.disks[i].disk_card_obj, COL_CARD, 0);
		lv_obj_set_style_border_color(ui_disk.disks[i].disk_card_obj, COL_BORDER, 0);
		lv_obj_set_style_border_width(ui_disk.disks[i].disk_card_obj, 1, 0);
		lv_obj_set_style_radius(ui_disk.disks[i].disk_card_obj, 10, 0);
		lv_obj_set_style_pad_hor(ui_disk.disks[i].disk_card_obj, 10, 0);
		lv_obj_set_style_pad_ver(ui_disk.disks[i].disk_card_obj, 6, 0);
		lv_obj_set_scrollbar_mode(ui_disk.disks[i].disk_card_obj, LV_SCROLLBAR_MODE_OFF);
		//lv_obj_remove_flag(ui_disk.disks[i].disk_card_obj, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_scrollable(ui_disk.disks[i].disk_card_obj, false);

		// Иконка слева
		ui_disk.disks[i].disk_icon = lv_image_create(ui_disk.disks[i].disk_card_obj);
		lv_image_set_src(ui_disk.disks[i].disk_icon, &hdd64);
		lv_obj_align(ui_disk.disks[i].disk_icon, LV_ALIGN_LEFT_MID, -5, 0);

		// Верхняя строка: Имя устройства (слева) и Объём used/total (справа)
		ui_disk.disks[i].disk_name_lbl = lv_label_create(ui_disk.disks[i].disk_card_obj);
		lv_label_set_text(ui_disk.disks[i].disk_name_lbl, "--");
		lv_obj_set_style_text_color(ui_disk.disks[i].disk_name_lbl, COL_TEXT_MAIN, 0);
		lv_obj_set_style_text_font(ui_disk.disks[i].disk_name_lbl, &lv_font_montserrat_18, 0);
		lv_obj_set_pos(ui_disk.disks[i].disk_name_lbl, content_x, 2);

		ui_disk.disks[i].disk_label_lbl = lv_label_create(ui_disk.disks[i].disk_card_obj);
		lv_label_set_text(ui_disk.disks[i].disk_label_lbl, "--");
		lv_obj_set_style_text_color(ui_disk.disks[i].disk_label_lbl, COL_TEXT_RED, 0);
		lv_obj_set_style_text_font(ui_disk.disks[i].disk_label_lbl, &lv_font_montserrat_16, 0);
		//lv_obj_set_pos(ui_disk.disks[i].disk_label_lbl, content_x, 2);
		lv_obj_align_to(ui_disk.disks[i].disk_label_lbl, ui_disk.disks[i].disk_name_lbl, LV_ALIGN_OUT_RIGHT_MID, 30, 0); 

		ui_disk.disks[i].disk_size_lbl = lv_label_create(ui_disk.disks[i].disk_card_obj);
		lv_label_set_text(ui_disk.disks[i].disk_size_lbl, "--");
		lv_obj_set_style_text_color(ui_disk.disks[i].disk_size_lbl, COL_TEXT_GREEN, 0);
		lv_obj_set_style_text_font(ui_disk.disks[i].disk_size_lbl, &lv_font_montserrat_16, 0);
		lv_obj_align(ui_disk.disks[i].disk_size_lbl, LV_ALIGN_TOP_RIGHT, 0, 4);

		// Средняя строка: Точка монтирования с обрезкой длинных путей в "..."
		ui_disk.disks[i].disk_mnt_lbl = lv_label_create(ui_disk.disks[i].disk_card_obj);
		lv_label_set_text(ui_disk.disks[i].disk_mnt_lbl, "--");
		lv_obj_set_style_text_color(ui_disk.disks[i].disk_mnt_lbl, COL_TEXT_MUTED, 0);
		lv_obj_set_style_text_font(ui_disk.disks[i].disk_mnt_lbl, &lv_font_montserrat_14, 0);
		lv_obj_set_width(ui_disk.disks[i].disk_mnt_lbl, 290);
		lv_label_set_long_mode(ui_disk.disks[i].disk_mnt_lbl, LV_LABEL_LONG_DOT);
		lv_obj_set_pos(ui_disk.disks[i].disk_mnt_lbl, content_x, 26);

		// Процент цифрой справа над прогресс-баром (опционально, очень читаемо)
		ui_disk.disks[i].disk_usage_lbl_perc = lv_label_create(ui_disk.disks[i].disk_card_obj);
		lv_label_set_text(ui_disk.disks[i].disk_usage_lbl_perc, "0%");
		lv_obj_set_style_text_color(ui_disk.disks[i].disk_usage_lbl_perc, COL_TEXT_MUTED, 0);
		lv_obj_set_style_text_font(ui_disk.disks[i].disk_usage_lbl_perc, &lv_font_montserrat_14, 0);
		lv_obj_align(ui_disk.disks[i].disk_usage_lbl_perc, LV_ALIGN_RIGHT_MID, 0, 2);

		// Нижняя строка: Стильный прогресс-бар на всю оставшуюся ширину (438 - 74 = 364px)
		ui_disk.disks[i].disk_usage_bar = lv_bar_create(ui_disk.disks[i].disk_card_obj);
		lv_obj_set_size(ui_disk.disks[i].disk_usage_bar, 374, 12);
		lv_obj_set_pos(ui_disk.disks[i].disk_usage_bar, content_x, 52);
		lv_bar_set_range(ui_disk.disks[i].disk_usage_bar, 0, 100);
		lv_bar_set_value(ui_disk.disks[i].disk_usage_bar, 0, LV_ANIM_OFF);
		lv_obj_set_style_bg_color(ui_disk.disks[i].disk_usage_bar, lv_color_hex(0x21262D), LV_PART_MAIN);
		lv_obj_set_style_bg_opa(ui_disk.disks[i].disk_usage_bar, LV_OPA_COVER, LV_PART_MAIN);
		lv_obj_set_style_border_color(ui_disk.disks[i].disk_usage_bar, lv_color_hex(0x28FF52), LV_PART_MAIN);
		lv_obj_set_style_border_width(ui_disk.disks[i].disk_usage_bar, 1, LV_PART_MAIN);
		lv_obj_set_style_radius(ui_disk.disks[i].disk_usage_bar, 5, LV_PART_MAIN);
		lv_obj_set_style_bg_color(ui_disk.disks[i].disk_usage_bar, lv_color_hex(0x28FF52), LV_PART_INDICATOR);
		lv_obj_set_style_radius(ui_disk.disks[i].disk_usage_bar, 5, LV_PART_INDICATOR);
	}
}

void ui_update_disk_entry(uint8_t entry, const char *name, const char *label, const char *mnt, uint64_t total, uint64_t avail, uint64_t used, uint8_t usage, uint8_t rota_flag, uint8_t hotplug_flag) {
	char total_h[64];
	char avail_h[64];
	char used_h[64];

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

	lv_label_set_text(ui_disk.disks[entry].disk_name_lbl, name);
	lv_label_set_text(ui_disk.disks[entry].disk_label_lbl, label);
	lv_label_set_text(ui_disk.disks[entry].disk_mnt_lbl, mnt);

	lv_label_set_text_fmt(ui_disk.disks[entry].disk_size_lbl, "%s / %s", used_h, total_h);
	lv_label_set_text_fmt(ui_disk.disks[entry].disk_usage_lbl_perc, "%u%%", usage);

	lv_bar_set_value(ui_disk.disks[entry].disk_usage_bar, usage, LV_ANIM_ON);
	lv_obj_set_style_bg_color(ui_disk.disks[entry].disk_usage_bar, usage > 80 ? COL_WARN_ACCENT : COL_CPU_ACCENT, LV_PART_INDICATOR);
}



void ui_create_networks_entries(uint8_t count) {
	memset(ui_network.entries, 0, sizeof(ui_network.entries));
	lv_obj_clean(tabs[TAB_NETWORK].container);

	const int area_w = 460;
	const int gap_x = 4;
	const int gap_y = 8;
	const int row_h = 84;
	const int content_x = 70; // отступ после иконки 64px

	lv_obj_set_scroll_dir(tabs[TAB_NETWORK].container, LV_DIR_VER);
	lv_obj_set_scrollbar_mode(tabs[TAB_NETWORK].container, LV_SCROLLBAR_MODE_AUTO);

	lv_obj_set_flex_flow(tabs[TAB_NETWORK].container, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_style_pad_all(tabs[TAB_NETWORK].container, 4, 0);    // внешний отступ от краёв экрана
	lv_obj_set_style_pad_row(tabs[TAB_NETWORK].container, 8, 0);    // вертикальный зазор между карточками
	lv_obj_set_scroll_dir(tabs[TAB_NETWORK].container, LV_DIR_VER);
	lv_obj_set_scrollbar_mode(tabs[TAB_NETWORK].container, LV_SCROLLBAR_MODE_AUTO);

	for (uint8_t i = 0; i < count; i++) {
		int x = gap_x;
		int y = gap_y + i * (row_h + gap_y);

		// Контейнер карточки
		ui_network.entries[i].network_card_obj = lv_obj_create(tabs[TAB_NETWORK].container);
		lv_obj_set_size(ui_network.entries[i].network_card_obj, area_w, row_h);
		lv_obj_set_pos(ui_network.entries[i].network_card_obj, x, y);
		lv_obj_set_style_bg_color(ui_network.entries[i].network_card_obj, COL_CARD, 0);
		lv_obj_set_style_border_color(ui_network.entries[i].network_card_obj, COL_BORDER, 0);
		lv_obj_set_style_border_width(ui_network.entries[i].network_card_obj, 1, 0);
		lv_obj_set_style_radius(ui_network.entries[i].network_card_obj, 10, 0);
		lv_obj_set_style_pad_hor(ui_network.entries[i].network_card_obj, 10, 0);
		lv_obj_set_style_pad_ver(ui_network.entries[i].network_card_obj, 6, 0);
		lv_obj_set_scrollbar_mode(ui_network.entries[i].network_card_obj, LV_SCROLLBAR_MODE_OFF);
		//lv_obj_remove_flag(ui_network.entries[i].network_card_obj, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_scrollable(ui_network.entries[i].network_card_obj, false);

		// Иконка интерфейса слева
		ui_network.entries[i].icon = lv_image_create(ui_network.entries[i].network_card_obj);
		lv_image_set_src(ui_network.entries[i].icon, &eth64);
		lv_obj_set_pos(ui_network.entries[i].icon, 0, 0);

		// --- ВЕРХНИЙ РЯД ---
		// Индикатор статуса (зелёный / красный кружок)
		ui_network.entries[i].status_dot = lv_obj_create(ui_network.entries[i].network_card_obj);
		lv_obj_set_size(ui_network.entries[i].status_dot, 10, 10);
		lv_obj_set_style_radius(ui_network.entries[i].status_dot, LV_RADIUS_CIRCLE, 0);
		lv_obj_set_style_bg_color(ui_network.entries[i].status_dot, COL_WARN_ACCENT, 0);
		lv_obj_set_style_border_width(ui_network.entries[i].status_dot, 0, 0);
		lv_obj_set_pos(ui_network.entries[i].status_dot, content_x, 7);

		// Имя интерфейса (enp3s0, wlan0 и т.д.)
		ui_network.entries[i].ifname_lbl = lv_label_create(ui_network.entries[i].network_card_obj);
		lv_obj_set_style_text_color(ui_network.entries[i].ifname_lbl, COL_TEXT_MAIN, 0);
		lv_obj_set_style_text_font(ui_network.entries[i].ifname_lbl, &lv_font_montserrat_18, 0);
		lv_obj_set_pos(ui_network.entries[i].ifname_lbl, content_x + 16, 2);
		lv_label_set_text(ui_network.entries[i].ifname_lbl, "--");

		// MAC-адрес в правом верхнем углу (мелким приглушённым шрифтом)
		ui_network.entries[i].mac_lbl = lv_label_create(ui_network.entries[i].network_card_obj);
		lv_obj_set_style_text_color(ui_network.entries[i].mac_lbl, COL_TEXT_MUTED, 0);
		lv_obj_set_style_text_font(ui_network.entries[i].mac_lbl, &lv_font_montserrat_14, 0);
		lv_obj_align(ui_network.entries[i].mac_lbl, LV_ALIGN_TOP_RIGHT, 0, 4);
		lv_label_set_text(ui_network.entries[i].mac_lbl, "--:--:--:--:--:--");

		// --- СРЕДНИЙ РЯД ---
		// IPv4-адрес акцентным цветом (сразу бросается в глаза)
		ui_network.entries[i].ip_lbl = lv_label_create(ui_network.entries[i].network_card_obj);
		lv_obj_set_style_text_color(ui_network.entries[i].ip_lbl, COL_TEXT_MUTED, 0);
		lv_obj_set_style_text_font(ui_network.entries[i].ip_lbl, &lv_font_montserrat_16, 0);
		lv_obj_set_pos(ui_network.entries[i].ip_lbl, content_x, 26);
		lv_label_set_text(ui_network.entries[i].ip_lbl, "--.--.--.--");

		// --- НИЖНИЙ РЯД ---
		// Счётчик трафика RX / TX аккуратной строкой снизу
		ui_network.entries[i].stat_lbl = lv_label_create(ui_network.entries[i].network_card_obj);
		lv_obj_set_style_text_color(ui_network.entries[i].stat_lbl, COL_TEXT_MUTED, 0);
		lv_obj_set_style_text_font(ui_network.entries[i].stat_lbl, &lv_font_montserrat_14, 0);
		lv_obj_set_pos(ui_network.entries[i].stat_lbl, content_x, 50);
		lv_label_set_text(ui_network.entries[i].stat_lbl, "RX: --   TX: --");
	}
}

void ui_update_network_entry(uint8_t entry, bool state, uint8_t type, const char *ifname, const uint8_t mac[6], const uint8_t ipv4[4], uint64_t rx, uint64_t tx, const char *ssid, uint8_t signal) {
	char rx_h[STR_LENGTH];
	char tx_h[STR_LENGTH];
	char mac_str[18];
	char ip_str[16];

	bin2mac(mac, mac_str, sizeof(mac_str));
	long2ip(ipv4, ip_str, sizeof(ip_str));
	format_bytes(rx, rx_h, sizeof(rx_h));
	format_bytes(tx, tx_h, sizeof(tx_h));

	if (state) lv_obj_set_style_bg_color(ui_network.entries[entry].status_dot, COL_DOT_ONLINE, 0);

	if (type == NET_DEV_TYPE_WIFI) {
		if (signal == 0 || signal >= 80) {
			lv_image_set_src(ui_network.entries[entry].icon, &wifi64_10);  // слабый сигнал (-80 dBm и хуже) или нет связи
		} else if (signal >= 68) {
			lv_image_set_src(ui_network.entries[entry].icon, &wifi64_50);  // средний (-68 .. -79 dBm)
		} else if (signal >= 56) {
			lv_image_set_src(ui_network.entries[entry].icon, &wifi64_80);  // хороший (-56 .. -67 dBm)
		} else {
			lv_image_set_src(ui_network.entries[entry].icon, &wifi64_100); // отличный (-1 .. -55 dBm)
		}
		lv_obj_set_size(ui_network.entries[entry].network_card_obj, 460, 100);

		if (ui_network.entries[entry].ssid_lbl == NULL) {
			ui_network.entries[entry].ssid_lbl = lv_label_create(ui_network.entries[entry].network_card_obj);
			lv_obj_set_style_text_color(ui_network.entries[entry].ssid_lbl, COL_TEXT_GREEN, 0);
			lv_obj_set_style_text_font(ui_network.entries[entry].ssid_lbl, &lv_font_montserrat_16, 0);
			lv_obj_set_pos(ui_network.entries[entry].ssid_lbl, 0, 72);
		}
		if (ssid != NULL && ssid[0] != '\0') {
			lv_label_set_text_fmt(ui_network.entries[entry].ssid_lbl, LV_SYMBOL_WIFI " SSID: %s, signal: -%d dBm", ssid, signal);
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
}
