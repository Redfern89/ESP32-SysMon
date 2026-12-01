#include "ui.h"

static lv_obj_t *tv = NULL;
static lv_obj_t *ramcpu_tile = NULL;
static lv_obj_t *tile_cpu_info = NULL;
static lv_obj_t *tile_disks = NULL;
static lv_obj_t *tile_network = NULL;
static lv_obj_t *tile_ram_info = NULL;

static lv_obj_t *label_header = NULL;
static lv_obj_t *label_status = NULL;
static lv_obj_t *status_dot = NULL;

static lv_obj_t *label_cpu_val = NULL;
static lv_obj_t *label_cpu_title = NULL;
static lv_obj_t *bar_cpu = NULL;

static lv_obj_t *label_ram_val = NULL;
static lv_obj_t *label_mem_title = NULL;
static lv_obj_t *bar_ram = NULL;

static lv_obj_t *label_temp_val = NULL;

static lv_obj_t *cpu_cores_scroll_box = NULL;
static lv_obj_t *core_bars[MAX_CPU_CORES] = {0};
static lv_obj_t *core_val_labels[MAX_CPU_CORES] = {0};
static lv_obj_t *core_clock_val_labels[MAX_CPU_CORES] = {0};

static lv_obj_t * cpu_chart;
static lv_chart_series_t * cpu_ser;

static lv_obj_t *label_cpu_grid_offline = NULL;

static lv_obj_t *disks_cards[MAX_DISKS] = {NULL};
static lv_obj_t *disk_icons[MAX_DISKS] = {0};
static lv_obj_t *disk_name_labels[MAX_DISKS] = {0};
static lv_obj_t *disk_size_labels[MAX_DISKS] = {0};
static lv_obj_t *disk_label_labels[MAX_DISKS] = {0};
static lv_obj_t *disk_mnt_labels[MAX_DISKS] = {0};
static lv_obj_t *disk_mnt_bars[MAX_DISKS] = {0};
static lv_obj_t *disk_perc_labels[MAX_DISKS] = {0};

static lv_obj_t *net_cards[MAX_NETWORK_DEV] = {0};
static lv_obj_t *net_icons[MAX_NETWORK_DEV] = {0};
static lv_obj_t *net_status_dots[MAX_NETWORK_DEV] = {0};
static lv_obj_t *net_ifname_labels[MAX_NETWORK_DEV] = {0};
static lv_obj_t *net_mac_labels[MAX_NETWORK_DEV] = {0};
static lv_obj_t *net_stat_labels[MAX_NETWORK_DEV] = {0};
static lv_obj_t *net_ipv4_labels[MAX_NETWORK_DEV] = {0}; 
static lv_obj_t *net_ssid_labels[MAX_NETWORK_DEV] = {0};

static lv_obj_t *ram_part_labels[MAX_RAM_MODULES] = {0};
static lv_obj_t *ram_manufac_labels[MAX_RAM_MODULES] = {0};
static lv_obj_t *ram_speed_labels[MAX_RAM_MODULES] = {0};
static lv_obj_t *ram_size_labels[MAX_RAM_MODULES] = {0};
static lv_obj_t *ram_type_labels[MAX_RAM_MODULES] = {0};

void create_metric_card(lv_obj_t *parent, int x, int y, int w, int h,
							   const char *header_text, const char *sub_title,
							   lv_color_t accent_color, const lv_image_dsc_t *icon,
							   lv_obj_t **out_val_label, lv_obj_t **out_bar,
							   lv_obj_t **out_sub_label, int info_padding_top)
{
	lv_obj_t *card = lv_obj_create(parent);
	lv_obj_set_size(card, w, h);
	lv_obj_set_pos(card, x, y);
	lv_obj_set_style_bg_color(card, COL_CARD, 0);
	lv_obj_set_style_border_color(card, COL_BORDER, 0);
	lv_obj_set_style_border_width(card, 2, 0);
	lv_obj_set_style_radius(card, 16, 0);
	lv_obj_set_style_pad_all(card, 14, 0);
	lv_obj_set_scrollbar_mode(card, LV_SCROLLBAR_MODE_OFF);

	// 1. ВЕРХНИЙ РЯД: Иконка 64x64 + Заголовок ("CPU" / "RAM") по центру высоты иконки
	lv_obj_t *lbl_header = lv_label_create(card);
	lv_label_set_text(lbl_header, header_text);
	lv_obj_set_style_text_color(lbl_header, accent_color, 0);
	lv_obj_set_style_text_font(lbl_header, &lv_font_unscii_16, 0);

	if (icon != NULL) {
		lv_obj_t *img_icon = lv_image_create(card);
		lv_image_set_src(img_icon, icon);
		lv_obj_align(img_icon, LV_ALIGN_TOP_LEFT, 0, 0);

		// Автоматически ставим текст справа от иконки (отступ 12px) и строго по её вертикальному центру!
		lv_obj_align_to(lbl_header, img_icon, LV_ALIGN_OUT_RIGHT_MID, 12, 0);
	} else {
		lv_obj_align(lbl_header, LV_ALIGN_TOP_LEFT, 0, 0);
	}

	// 2. ВТОРОЙ РЯД: Подзаголовок (модель CPU / инфо), спускаем ровно под иконку (64px + 8px отступ = 72px)
	lv_obj_t *lbl_sub = lv_label_create(card);
	lv_label_set_text(lbl_sub, sub_title);
	lv_obj_set_width(lbl_sub, w - 32);
	lv_label_set_long_mode(lbl_sub, LV_LABEL_LONG_WRAP);
	lv_obj_set_style_text_color(lbl_sub, lv_color_hex(0x00FF00), 0);
	lv_obj_set_style_text_font(lbl_sub, &lv_font_montserrat_16, 0);
	lv_obj_align(lbl_sub, LV_ALIGN_TOP_LEFT, 0, info_padding_top);

	// 3. ТРЕТИЙ РЯД: Основные цифры (проценты / температура / память) ставим прямо над прогресс-баром
	lv_obj_t *lbl_val = lv_label_create(card);
	lv_label_set_text(lbl_val, "-- %");
	lv_obj_set_style_text_color(lbl_val, COL_TEXT_MAIN, 0);
	lv_obj_set_style_text_font(lbl_val, &lv_font_unscii_16, 0);
	lv_obj_align(lbl_val, LV_ALIGN_BOTTOM_LEFT, 0, -26);

	lv_obj_t *bar_back = lv_bar_create(card);
	lv_obj_set_size(bar_back, w - 32, 16);
	lv_obj_align(bar_back, LV_ALIGN_BOTTOM_MID, 0, 0);
	lv_bar_set_range(bar_back, 0, 100);
	lv_bar_set_value(bar_back, 0, 100);
	lv_obj_set_style_bg_color(bar_back, COL_BLACK, LV_PART_INDICATOR);

	// 4. НИЖНИЙ РЯД: Прогресс-бар в самом низу карточки
	lv_obj_t *bar = lv_bar_create(card);
	lv_obj_set_size(bar, w - 32, 16);
	lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, 0);
	lv_bar_set_range(bar, 0, 100);
	lv_bar_set_value(bar, 0, LV_ANIM_OFF);

	lv_obj_set_style_bg_color(bar, lv_color_hex(0x21262D), LV_PART_MAIN);
	lv_obj_set_style_radius(bar, 5, LV_PART_MAIN);
	lv_obj_set_style_bg_color(bar, accent_color, LV_PART_INDICATOR);
	lv_obj_set_style_radius(bar, 5, LV_PART_INDICATOR);

	if (out_sub_label != NULL) {
		*out_sub_label = lbl_sub;
	}

	*out_val_label = lbl_val;
	*out_bar = bar;
}

void create_metric_boottom_card(lv_obj_t *parent, int x, int y, int w, int h, 
                                       const lv_image_dsc_t *icon, const char *temp,
                                       lv_obj_t **out_val_label) {
	lv_obj_t *card = lv_obj_create(parent);
	lv_obj_set_size(card, w, h);
	lv_obj_set_pos(card, x, y);
	lv_obj_set_style_bg_color(card, COL_CARD, 0);
	lv_obj_set_style_border_color(card, COL_BORDER, 0);
	lv_obj_set_style_border_width(card, 2, 0);
	lv_obj_set_style_radius(card, 16, 0);
	lv_obj_set_style_pad_all(card, 14, 0);
	lv_obj_set_scrollbar_mode(card, LV_SCROLLBAR_MODE_OFF);

	lv_obj_t *img = NULL;
	if (icon != NULL) {
		img = lv_image_create(card);
		lv_image_set_src(img, icon);
		lv_obj_align(img, LV_ALIGN_LEFT_MID, 0, 0);
	}

	lv_obj_t *label_temp = lv_label_create(card);
	lv_label_set_text(label_temp, temp);
	lv_label_set_long_mode(label_temp, LV_LABEL_LONG_WRAP);
	lv_obj_set_style_text_color(label_temp, COL_TEMP, 0);
	lv_obj_set_style_text_font(label_temp, &lv_font_montserrat_16, 0);

	if (img != NULL) {
		lv_obj_set_width(label_temp, w - 32 - icon->header.w - 12);
		lv_obj_align_to(label_temp, img, LV_ALIGN_OUT_RIGHT_MID, 12, 0);
	} else {
		lv_obj_set_width(label_temp, w - 32);
		lv_obj_align(label_temp, LV_ALIGN_LEFT_MID, 0, 0);
	}

	// Сохраняем указатель наружу!
	if (out_val_label != NULL) {
		*out_val_label = label_temp;
	}
}

void ui_create_cpu_cores_grid(uint8_t count) {
    if (count > MAX_CPU_CORES) count = MAX_CPU_CORES;

    // Настраиваем строго вертикальный скролл (чтобы не конфликтовал со свайпом страниц!)
    //lv_obj_add_flag(cpu_cores_scroll_box, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_scrollable(cpu_cores_scroll_box, true);
    lv_obj_set_scroll_dir(cpu_cores_scroll_box, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(cpu_cores_scroll_box, LV_SCROLLBAR_MODE_AUTO); // Полоска прокрутки появится сама, если строк > 4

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
        lv_obj_t *row_cont = lv_obj_create(cpu_cores_scroll_box);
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
        lv_obj_set_style_text_color(lbl_name, COL_TEXT_MUTED, 0);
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
        lv_obj_set_style_radius(bar, 4, LV_PART_MAIN);
        lv_obj_set_style_bg_color(bar, COL_CPU_ACCENT, LV_PART_INDICATOR);
        lv_obj_set_style_radius(bar, 4, LV_PART_INDICATOR);

		lv_obj_t *lbl_clock = lv_label_create(row_cont);
        lv_label_set_text(lbl_clock, "0%");
        lv_obj_set_style_text_color(lbl_clock, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_clock, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_clock, LV_ALIGN_BOTTOM_LEFT, 0, 0);
		lv_label_set_text(lbl_clock, "-- MHz");

        core_bars[i] = bar;
        core_val_labels[i] = lbl_pct;
		core_clock_val_labels[i] = lbl_clock;
    }
}

void create_cpu_monitor(lv_obj_t * parent) {
    cpu_chart = lv_chart_create(parent);
    lv_obj_set_size(cpu_chart, 454, 135);
	lv_obj_set_pos(cpu_chart, 2, 140);

	lv_obj_set_style_bg_color(cpu_chart, COL_BG, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(cpu_chart, LV_OPA_COVER, LV_PART_MAIN);

    lv_chart_set_type(cpu_chart, LV_CHART_TYPE_BAR);
    lv_chart_set_update_mode(cpu_chart, LV_CHART_UPDATE_MODE_SHIFT);
    lv_chart_set_point_count(cpu_chart, 135);
    lv_chart_set_range(cpu_chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    //lv_obj_set_style_pad_column(cpu_chart, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_column(cpu_chart, -2, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cpu_chart, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_bottom(cpu_chart, -2, LV_PART_MAIN);
    cpu_ser = lv_chart_add_series(cpu_chart, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_all_value(cpu_chart, cpu_ser, 0);

	lv_obj_t *cpu_chart_title = lv_label_create(cpu_chart);
	lv_obj_align(cpu_chart_title, LV_ALIGN_TOP_LEFT, 2, 2);
	lv_label_set_text(cpu_chart_title, "CPU utilization");
	lv_obj_set_style_text_color(cpu_chart_title, COL_TEXT_RED, 0);
	lv_obj_set_style_text_font(cpu_chart_title, &lv_font_unscii_16, 0);

	lv_obj_set_style_line_dash_width(cpu_chart, 4, LV_PART_MAIN);
	lv_obj_set_style_line_dash_gap(cpu_chart, 4, LV_PART_MAIN);
}

void init_ui(lv_disp_t *disp) {
    // 1. Настраиваем главный экран
    lv_obj_t *scr = lv_disp_get_scr_act(disp);
    lv_obj_set_style_bg_color(scr, COL_BG, 0);
    lv_obj_set_scrollbar_mode(scr, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollable(scr, false);

	label_header = lv_label_create(scr);
	lv_label_set_text(label_header, "OFFLINE");
	lv_obj_set_style_text_color(label_header, COL_TEXT_RED, 0);
	lv_obj_set_style_text_font(label_header, &lv_font_unscii_16, 0);
	lv_obj_set_pos(label_header, 15, 10);

	label_status = lv_label_create(scr);
	lv_label_set_text(label_status, "WAITING USB...");
	lv_obj_set_style_text_color(label_status, COL_TEXT_MUTED, 0);
	lv_obj_set_style_text_font(label_status, &lv_font_montserrat_16, 0);
	lv_obj_align(label_status, LV_ALIGN_TOP_RIGHT, -20, 10);

	status_dot = lv_obj_create(scr);
	lv_obj_set_size(status_dot, 10, 10);
	lv_obj_set_style_radius(status_dot, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(status_dot, COL_WARN_ACCENT, 0); // Изначально красный
	lv_obj_set_style_border_width(status_dot, 0, 0);
	lv_obj_align_to(status_dot, label_status, LV_ALIGN_OUT_LEFT_MID, -8, 0);

    // 2. Создаём Tileview и вкладки
    tv = lv_tileview_create(scr);
    lv_obj_set_pos(tv, 10, 40);
    lv_obj_set_size(tv, 470, 290);
    lv_obj_set_style_bg_opa(tv, LV_OPA_TRANSP, 0);

    ramcpu_tile   = lv_tileview_add_tile(tv, 0, 0, LV_DIR_ALL);
    tile_cpu_info = lv_tileview_add_tile(tv, 1, 0, LV_DIR_ALL);
	tile_disks    = lv_tileview_add_tile(tv, 2, 0, LV_DIR_ALL);
	tile_network  = lv_tileview_add_tile(tv, 3, 0, LV_DIR_ALL);
	tile_ram_info = lv_tileview_add_tile(tv, 4, 0, LV_DIR_ALL);

    // 3. Создаём карточки на первой вкладке
    create_metric_card(ramcpu_tile, 2, 0, 225, 220, "CPU", "Waiting for data", COL_CPU_ACCENT, &cpu64, &label_cpu_val, &bar_cpu, &label_cpu_title, 72);
    create_metric_card(ramcpu_tile, 232, 0, 225, 220, "RAM", "Waiting for data", COL_RAM_ACCENT, &chip64, &label_ram_val, &bar_ram, &label_mem_title, 58);
	create_metric_boottom_card(ramcpu_tile, 2, 225, 454, 45, &temp32, "Waiting for data", &label_temp_val);

    cpu_cores_scroll_box = lv_obj_create(tile_cpu_info);
    lv_obj_set_size(cpu_cores_scroll_box, 470, 135);
    lv_obj_set_pos(cpu_cores_scroll_box, 0, 0);
    lv_obj_set_style_bg_opa(cpu_cores_scroll_box, LV_OPA_TRANSP, 0); // Прозрачный фон
    lv_obj_set_style_border_width(cpu_cores_scroll_box, 0, 0);
    lv_obj_set_style_pad_all(cpu_cores_scroll_box, 0, 0);
    lv_obj_set_style_pad_right(cpu_cores_scroll_box, 8, 0); // Небольшой отступ справа под скроллбар

	ui_clean_cpu_cores_grid();
	create_cpu_monitor(tile_cpu_info);
}

void ui_create_ram_cards(uint8_t ram_cards_count) {
    const int area_w = 460;
    const int gap_x = 4;
    const int gap_y = 8;
    const int row_h = 100;
    const int content_x = 64; // отступ справа от иконки hdd64 (64px + 10px)

    // Если дисков много (больше 3), разрешаем вертикальный скролл на tile3
    lv_obj_set_scroll_dir(tile_ram_info, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(tile_ram_info, LV_SCROLLBAR_MODE_AUTO);

    for (uint8_t i = 0; i < ram_cards_count; i++) {
        int x = gap_x;
        int y = gap_y + i * (row_h + gap_y);

        lv_obj_t *ram_card = lv_obj_create(tile_ram_info);
        lv_obj_set_size(ram_card, area_w, row_h);
        lv_obj_set_pos(ram_card, x, y);
        lv_obj_set_style_bg_color(ram_card, COL_CARD, 0);
        lv_obj_set_style_border_color(ram_card, COL_BORDER, 0);
        lv_obj_set_style_border_width(ram_card, 1, 0);
        lv_obj_set_style_radius(ram_card, 10, 0);
        lv_obj_set_style_pad_hor(ram_card, 10, 0);
        lv_obj_set_style_pad_ver(ram_card, 6, 0);
        lv_obj_set_scrollbar_mode(ram_card, LV_SCROLLBAR_MODE_OFF);
    	//lv_obj_remove_flag(row_cont, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_scrollable(ram_card, false);

        lv_obj_t *ram_img = lv_image_create(ram_card);
        lv_image_set_src(ram_img, &chip64);
        lv_obj_align(ram_img, LV_ALIGN_LEFT_MID, -2, 0);

        lv_obj_t *lbl_ram_part = lv_label_create(ram_card);
        lv_label_set_text(lbl_ram_part, "--");
        lv_obj_set_style_text_color(lbl_ram_part, COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(lbl_ram_part, &lv_font_montserrat_18, 0);
        lv_obj_set_pos(lbl_ram_part, content_x +10, 2);

        lv_obj_t *lbl_type = lv_label_create(ram_card);
        lv_label_set_text(lbl_type, "--");
        lv_obj_set_style_text_color(lbl_type, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_type, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_type, LV_ALIGN_TOP_RIGHT, 0, 2);

        lv_obj_t *lbl_man = lv_label_create(ram_card);
        lv_label_set_text(lbl_man, "Manufacturer: --");
        lv_obj_set_style_text_color(lbl_man, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_man, &lv_font_montserrat_14, 0);
        lv_obj_set_width(lbl_man, 290);
        lv_label_set_long_mode(lbl_man, LV_LABEL_LONG_DOT);
        lv_obj_set_pos(lbl_man, content_x +10, 26);

        lv_obj_t *lbl_speed = lv_label_create(ram_card);
        lv_label_set_text(lbl_speed, "Speed: --");
        lv_obj_set_style_text_color(lbl_speed, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_speed, &lv_font_montserrat_14, 0);
        lv_obj_set_width(lbl_speed, 290);
        lv_label_set_long_mode(lbl_speed, LV_LABEL_LONG_DOT);
        lv_obj_set_pos(lbl_speed, content_x +10, 46);

        lv_obj_t *lbl_size = lv_label_create(ram_card);
        lv_label_set_text(lbl_size, "Size: --");
        lv_obj_set_style_text_color(lbl_size, COL_TEXT_GREEN, 0);
        lv_obj_set_style_text_font(lbl_size, &lv_font_montserrat_16, 0);
        lv_obj_set_width(lbl_size, 290);
        lv_label_set_long_mode(lbl_size, LV_LABEL_LONG_DOT);
        lv_obj_set_pos(lbl_size, content_x +10, 68);

		ram_size_labels[i] = lbl_size;
		ram_type_labels[i] = lbl_type;
		ram_manufac_labels[i] = lbl_man;
		ram_speed_labels[i] = lbl_speed;
		ram_part_labels[i] = lbl_ram_part;
	}
}

void ui_create_disk_cards(uint8_t disks_count) {
    const int area_w = 460;
    const int gap_x = 4;
    const int gap_y = 8;
    const int row_h = 84;
    const int content_x = 64; // отступ справа от иконки hdd64 (64px + 10px)

    // Если дисков много (больше 3), разрешаем вертикальный скролл на tile3
    lv_obj_set_scroll_dir(tile_disks, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(tile_disks, LV_SCROLLBAR_MODE_AUTO);

    for (uint8_t i = 0; i < disks_count; i++) {
        int x = gap_x;
        int y = gap_y + i * (row_h + gap_y);

        // Карточка диска
        lv_obj_t *disk_card = lv_obj_create(tile_disks);
        lv_obj_set_size(disk_card, area_w, row_h);
        lv_obj_set_pos(disk_card, x, y);
        lv_obj_set_style_bg_color(disk_card, COL_CARD, 0);
        lv_obj_set_style_border_color(disk_card, COL_BORDER, 0);
        lv_obj_set_style_border_width(disk_card, 1, 0);
        lv_obj_set_style_radius(disk_card, 10, 0);
        lv_obj_set_style_pad_hor(disk_card, 10, 0);
        lv_obj_set_style_pad_ver(disk_card, 6, 0);
        lv_obj_set_scrollbar_mode(disk_card, LV_SCROLLBAR_MODE_OFF);
    	//lv_obj_remove_flag(row_cont, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_scrollable(disk_card, false);

        // Иконка слева
        lv_obj_t *disk_icon = lv_image_create(disk_card);
        lv_image_set_src(disk_icon, &hdd64);
        lv_obj_align(disk_icon, LV_ALIGN_LEFT_MID, -5, 0);

        // Верхняя строка: Имя устройства (слева) и Объём used/total (справа)
        lv_obj_t *lbl_disk_name = lv_label_create(disk_card);
        lv_label_set_text(lbl_disk_name, "--");
        lv_obj_set_style_text_color(lbl_disk_name, COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(lbl_disk_name, &lv_font_montserrat_18, 0);
        lv_obj_set_pos(lbl_disk_name, content_x, 2);

		lv_obj_t *lbl_disk_label = lv_label_create(disk_card);
        lv_label_set_text(lbl_disk_label, "--");
        lv_obj_set_style_text_color(lbl_disk_label, COL_TEXT_RED, 0);
        lv_obj_set_style_text_font(lbl_disk_label, &lv_font_montserrat_16, 0);
        //lv_obj_set_pos(lbl_disk_label, content_x, 2);
		lv_obj_align_to(lbl_disk_label, lbl_disk_name, LV_ALIGN_OUT_RIGHT_MID, 30, 0); 

        lv_obj_t *lbl_disk_size = lv_label_create(disk_card);
        lv_label_set_text(lbl_disk_size, "--");
        lv_obj_set_style_text_color(lbl_disk_size, COL_TEXT_GREEN, 0);
        lv_obj_set_style_text_font(lbl_disk_size, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_disk_size, LV_ALIGN_TOP_RIGHT, 0, 4);

        // Средняя строка: Точка монтирования с обрезкой длинных путей в "..."
        lv_obj_t *lbl_disk_mnt = lv_label_create(disk_card);
        lv_label_set_text(lbl_disk_mnt, "--");
        lv_obj_set_style_text_color(lbl_disk_mnt, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_disk_mnt, &lv_font_montserrat_14, 0);
        lv_obj_set_width(lbl_disk_mnt, 290);
        lv_label_set_long_mode(lbl_disk_mnt, LV_LABEL_LONG_DOT);
        lv_obj_set_pos(lbl_disk_mnt, content_x, 26);

        // Процент цифрой справа над прогресс-баром (опционально, очень читаемо)
        lv_obj_t *lbl_disk_perc = lv_label_create(disk_card);
        lv_label_set_text(lbl_disk_perc, "0%");
        lv_obj_set_style_text_color(lbl_disk_perc, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_disk_perc, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_disk_perc, LV_ALIGN_RIGHT_MID, 0, 2);

        // Нижняя строка: Стильный прогресс-бар на всю оставшуюся ширину (438 - 74 = 364px)
        lv_obj_t *bar_disk_usage = lv_bar_create(disk_card);
        lv_obj_set_size(bar_disk_usage, 374, 12);
        lv_obj_set_pos(bar_disk_usage, content_x, 52);
        lv_bar_set_range(bar_disk_usage, 0, 100);
        lv_bar_set_value(bar_disk_usage, 0, LV_ANIM_OFF);

        // Фон прогресс-бара (тёмный трек)
        lv_obj_set_style_bg_color(bar_disk_usage, lv_color_hex(0x1E242B), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(bar_disk_usage, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(bar_disk_usage, 4, LV_PART_MAIN);

        // Индикатор прогресс-бара (пилюля)
        lv_obj_set_style_bg_color(bar_disk_usage, COL_TEXT_GREEN, LV_PART_INDICATOR);
        lv_obj_set_style_radius(bar_disk_usage, 4, LV_PART_INDICATOR);

		disks_cards[i]       = disk_card;
		disk_icons[i]        = disk_icon;
        disk_name_labels[i]  = lbl_disk_name;
        disk_size_labels[i]  = lbl_disk_size;
		disk_label_labels[i] = lbl_disk_label;
        disk_mnt_labels[i]   = lbl_disk_mnt;
        disk_perc_labels[i]  = lbl_disk_perc;
        disk_mnt_bars[i]     = bar_disk_usage;
    }
}

void ui_create_net_cards(uint8_t count) {
    const int area_w = 460;
    const int gap_x = 4;
    const int gap_y = 8;
    const int row_h = 84;
    const int content_x = 70; // отступ после иконки 64px

    lv_obj_set_scroll_dir(tile_network, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(tile_network, LV_SCROLLBAR_MODE_AUTO);

    lv_obj_set_flex_flow(tile_network, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(tile_network, 4, 0);    // внешний отступ от краёв экрана
    lv_obj_set_style_pad_row(tile_network, 8, 0);    // вертикальный зазор между карточками
    lv_obj_set_scroll_dir(tile_network, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(tile_network, LV_SCROLLBAR_MODE_AUTO);

    for (uint8_t i = 0; i < count; i++) {
        int x = gap_x;
        int y = gap_y + i * (row_h + gap_y);

        // Контейнер карточки
        lv_obj_t *row_cont = lv_obj_create(tile_network);
        lv_obj_set_size(row_cont, area_w, row_h);
        lv_obj_set_pos(row_cont, x, y);
        lv_obj_set_style_bg_color(row_cont, COL_CARD, 0);
        lv_obj_set_style_border_color(row_cont, COL_BORDER, 0);
        lv_obj_set_style_border_width(row_cont, 1, 0);
        lv_obj_set_style_radius(row_cont, 10, 0);
        lv_obj_set_style_pad_hor(row_cont, 10, 0);
        lv_obj_set_style_pad_ver(row_cont, 6, 0);
        lv_obj_set_scrollbar_mode(row_cont, LV_SCROLLBAR_MODE_OFF);
        //lv_obj_remove_flag(row_cont, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_scrollable(row_cont, false);

        // Иконка интерфейса слева
        lv_obj_t *net_icon = lv_image_create(row_cont);
        lv_image_set_src(net_icon, &eth64);
        lv_obj_set_pos(net_icon, 0, 0);

        // --- ВЕРХНИЙ РЯД ---
        // Индикатор статуса (зелёный / красный кружок)
        lv_obj_t *net_status_dot = lv_obj_create(row_cont);
        lv_obj_set_size(net_status_dot, 10, 10);
        lv_obj_set_style_radius(net_status_dot, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(net_status_dot, COL_WARN_ACCENT, 0);
        lv_obj_set_style_border_width(net_status_dot, 0, 0);
        lv_obj_set_pos(net_status_dot, content_x, 7);

        // Имя интерфейса (enp3s0, wlan0 и т.д.)
        lv_obj_t *lbl_ifname = lv_label_create(row_cont);
        lv_obj_set_style_text_color(lbl_ifname, COL_TEXT_MAIN, 0);
        lv_obj_set_style_text_font(lbl_ifname, &lv_font_montserrat_18, 0);
        lv_obj_set_pos(lbl_ifname, content_x + 16, 2);
        lv_label_set_text(lbl_ifname, "--");

        // MAC-адрес в правом верхнем углу (мелким приглушённым шрифтом)
        lv_obj_t *lbl_mac = lv_label_create(row_cont);
        lv_obj_set_style_text_color(lbl_mac, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_mac, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_mac, LV_ALIGN_TOP_RIGHT, 0, 4);
        lv_label_set_text(lbl_mac, "--:--:--:--:--:--");

        // --- СРЕДНИЙ РЯД ---
        // IPv4-адрес акцентным цветом (сразу бросается в глаза)
        lv_obj_t *lbl_ipv4 = lv_label_create(row_cont);
        lv_obj_set_style_text_color(lbl_ipv4, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_ipv4, &lv_font_montserrat_16, 0);
        lv_obj_set_pos(lbl_ipv4, content_x, 26);
        lv_label_set_text(lbl_ipv4, "--.--.--.--");

        // --- НИЖНИЙ РЯД ---
        // Счётчик трафика RX / TX аккуратной строкой снизу
        lv_obj_t *lbl_stat = lv_label_create(row_cont);
        lv_obj_set_style_text_color(lbl_stat, COL_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lbl_stat, &lv_font_montserrat_14, 0);
        lv_obj_set_pos(lbl_stat, content_x, 50);
        lv_label_set_text(lbl_stat, "RX: --   TX: --");

        // Сохраняем указатели в массивы
		net_cards[i]        = row_cont;
        net_icons[i]        = net_icon;
        net_status_dots[i]  = net_status_dot;
        net_ifname_labels[i]= lbl_ifname;
        net_ipv4_labels[i]  = lbl_ipv4;
        net_mac_labels[i]   = lbl_mac;
        net_stat_labels[i]  = lbl_stat;
    }
}

void ui_update_net_card(uint8_t card, uint8_t type, const char *ifname, const uint8_t mac[6], const uint8_t ipv4[4], uint64_t rx, uint64_t tx, const char *ssid, uint8_t signal) {
	char rx_h[STR_LENGTH];
	char tx_h[STR_LENGTH];
	char mac_str[18];
	char ip_str[16];

	snprintf(mac_str, sizeof(mac_str), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
	snprintf(ip_str, sizeof(ip_str), "%u.%u.%u.%u", ipv4[0], ipv4[1], ipv4[2], ipv4[3]);

	format_bytes(rx, rx_h, sizeof(rx_h));
	format_bytes(tx, tx_h, sizeof(tx_h));

	if (type == NET_DEV_TYPE_WIFI) {
		if (signal == 0 || signal >= 80) {
			lv_image_set_src(net_icons[card], &wifi64_10);  // слабый сигнал (-80 dBm и хуже) или нет связи
		} else if (signal >= 68) {
			lv_image_set_src(net_icons[card], &wifi64_50);  // средний (-68 .. -79 dBm)
		} else if (signal >= 56) {
			lv_image_set_src(net_icons[card], &wifi64_80);  // хороший (-56 .. -67 dBm)
		} else {
			lv_image_set_src(net_icons[card], &wifi64_100); // отличный (-1 .. -55 dBm)
		}
		lv_obj_set_size(net_cards[card], 460, 100);

		if (net_ssid_labels[card] == NULL) {
			net_ssid_labels[card] = lv_label_create(net_cards[card]);
			lv_obj_set_style_text_color(net_ssid_labels[card], COL_TEXT_GREEN, 0);
			lv_obj_set_style_text_font(net_ssid_labels[card], &lv_font_montserrat_16, 0);
			lv_obj_set_pos(net_ssid_labels[card], 0, 72);
		}
		if (ssid != NULL && ssid[0] != '\0') {
			lv_label_set_text_fmt(net_ssid_labels[card], LV_SYMBOL_WIFI " SSID: %s, signal: -%d dBm", ssid, signal);
		} else {
			lv_label_set_text(net_ssid_labels[card], LV_SYMBOL_WIFI " Disconnected");
		}
	} else if (type == NET_DEV_TYPE_TUN || type == NET_DEV_TYPE_TAP) {
		lv_image_set_src(net_icons[card], &tunnel64);
	} else if (type == NET_DEV_TYPE_ETH) {
		lv_image_set_src(net_icons[card], &eth64);
	}

	lv_label_set_text(net_ifname_labels[card], ifname);
	lv_label_set_text_fmt(net_ipv4_labels[card], "IP: %s", ip_str);
	lv_label_set_text_fmt(net_mac_labels[card], "MAC: %s", mac_str);
	lv_label_set_text_fmt(net_stat_labels[card], "RX: %s  TX: %s", rx_h, tx_h);
}

void ui_update_disk_card(uint8_t lbl, const char *name, const char *label, const char *mnt, uint64_t total, uint64_t avail, uint64_t used, uint8_t usage, uint8_t rota_flag, uint8_t hotplug_flag) {
	char total_h[64];
	char avail_h[64];
	char used_h[64];

	format_bytes(total, total_h, sizeof(total_h));
	format_bytes(avail, avail_h, sizeof(avail_h));
	format_bytes(used, used_h, sizeof(used_h));

	lv_label_set_text(disk_name_labels[lbl], name);
	lv_label_set_text_fmt(disk_size_labels[lbl], "%s / %s", used_h, total_h);
	lv_label_set_text(disk_mnt_labels[lbl], mnt);
	lv_bar_set_value(disk_mnt_bars[lbl], usage, LV_ANIM_ON);
	lv_label_set_text_fmt(disk_perc_labels[lbl], "%u%% (%s free)", usage, avail_h);
	lv_obj_set_style_bg_color(disk_mnt_bars[lbl], usage > 80 ? COL_WARN_ACCENT : COL_RAM_ACCENT, LV_PART_INDICATOR);

	if (!rota_flag) {
		lv_image_set_src(disk_icons[lbl], &ssd64);
	}

	if (hotplug_flag) {
		lv_image_set_src(disk_icons[lbl], &hotplug64);
	}

	if (strncmp(name, "mmcblk", 6) == 0) {
		lv_image_set_src(disk_icons[lbl], &mmc64);
	}

	if (strncmp(name, "nvme", 4) == 0) {
		lv_image_set_src(disk_icons[lbl], &nvme64);
	}

	if (strncmp(name, "loop", 4) == 0) {
		lv_image_set_src(disk_icons[lbl], &loop64);
	}

	if (label != NULL && label[0] != '\0') {
		lv_label_set_text(disk_label_labels[lbl], label);
	} else {
		lv_label_set_text(disk_label_labels[lbl], "");
	}


}

void ui_update_header(const char *whoami, const char *hostname) {
	if (label_header != NULL) {
		lv_label_set_text_fmt(label_header, "%s@%s", whoami, hostname);
	}
}

void ui_update_online(bool is_online) {
	if (is_online) {
		lv_label_set_text(label_status, "ONLINE");
		lv_obj_set_style_text_color(label_status, COL_RAM_ACCENT, 0);
		lv_obj_set_style_bg_color(status_dot, COL_DOT_ONLINE, 0);
		lv_obj_align_to(status_dot, label_status, LV_ALIGN_OUT_LEFT_MID, -8, 0);
		lv_obj_del(label_cpu_grid_offline);
	} else {
		lv_label_set_text(label_status, "WAITING USB...");
		lv_obj_set_style_text_color(label_status, COL_TEXT_MUTED, 0);
		lv_obj_set_style_bg_color(status_dot, COL_WARN_ACCENT, 0);
		lv_obj_align_to(status_dot, label_status, LV_ALIGN_OUT_LEFT_MID, -8, 0);
		lv_label_set_text(label_header, "OFFLINE");
		lv_label_set_text(label_cpu_title, "Waiting for data");
		lv_label_set_text(label_mem_title, "Waiting for data");
		lv_label_set_text(label_temp_val, "Waiting for data");
		lv_label_set_text(label_cpu_val, "-- %");
		lv_label_set_text(label_ram_val, "-- %");
		lv_bar_set_value(bar_cpu, 0, LV_ANIM_ON);
		lv_bar_set_value(bar_ram, 0, LV_ANIM_ON);
		ui_clean_cpu_cores_grid();
		lv_chart_set_all_value(cpu_chart, cpu_ser, 0);
		label_cpu_grid_offline = lv_label_create(cpu_chart);
		lv_obj_center(label_cpu_grid_offline);
		lv_label_set_text(label_cpu_grid_offline, "Waiting for data");
		lv_obj_set_style_text_color(label_cpu_grid_offline, COL_TEXT_MUTED, 0);
		lv_obj_set_style_text_font(label_cpu_grid_offline, &lv_font_montserrat_16, 0);
		ui_disks_cards_clean();
		ui_net_cards_clean();
		ui_ram_cards_clean();
	}
}

void ui_update_cpu_name(const char *cpu_name) {
	if (strcmp(lv_label_get_text(label_cpu_title), cpu_name) != 0) {
		lv_label_set_text(label_cpu_title, cpu_name);
	}
}

void ui_update_cpu_usage(int value) {
	lv_label_set_text_fmt(label_cpu_val, "%u%%", value);
	lv_bar_set_value(bar_cpu, value, LV_ANIM_ON);
	lv_obj_set_style_bg_color(bar_cpu, value > 80 ? COL_WARN_ACCENT : COL_CPU_ACCENT, LV_PART_INDICATOR);
	lv_chart_set_next_value(cpu_chart, cpu_ser, value);
}

void ui_update_ram_usage(int value) {
	lv_label_set_text_fmt(label_ram_val, "%u%%", value);
	lv_bar_set_value(bar_ram, value, LV_ANIM_ON);
	lv_obj_set_style_bg_color(bar_ram, value > 80 ? COL_WARN_ACCENT : COL_RAM_ACCENT, LV_PART_INDICATOR);
}

void ui_update_ram_stats(uint64_t total, uint64_t free, uint64_t avail, uint8_t usage) {
	char total_h[64];
	char free_h[64];
	char avail_h[64];

	format_bytes(total, total_h, sizeof(total_h));
	format_bytes(free, free_h, sizeof(free_h));
	format_bytes(avail, avail_h, sizeof(avail_h));

	lv_label_set_text_fmt(label_mem_title, "Total: %s\nFree: %s\nAvail: %s", total_h, free_h, avail_h);

	lv_label_set_text_fmt(label_ram_val, "%u%%", usage);
	lv_bar_set_value(bar_ram, usage, LV_ANIM_ON);
	lv_obj_set_style_bg_color(bar_ram, usage > 80 ? COL_WARN_ACCENT : COL_RAM_ACCENT, LV_PART_INDICATOR);
}

void ui_update_temp_val(const char *value) {
	if (strcmp(lv_label_get_text(label_temp_val), value) != 0) {
		lv_label_set_text(label_temp_val, value);
	}
}

void ui_update_cpu_core_usage(uint8_t cpu_core, uint8_t cpu_core_load, uint16_t clock) {
	lv_bar_set_value(core_bars[cpu_core], cpu_core_load, LV_ANIM_ON);
	lv_label_set_text_fmt(core_val_labels[cpu_core], "%u%%", cpu_core_load);
	lv_obj_set_style_bg_color(core_bars[cpu_core], cpu_core_load > 80 ? COL_WARN_ACCENT : COL_CPU_ACCENT, LV_PART_INDICATOR);
	lv_label_set_text_fmt(core_clock_val_labels[cpu_core], LV_SYMBOL_SHUFFLE " %u MHz", clock);
}

void ui_update_ram_info_card(uint8_t card, const char* size, const char *type, const char *manufac, const char *speed, const char *part) {
	lv_label_set_text_fmt(ram_size_labels[card], "Size: %s", size);
	lv_label_set_text(ram_type_labels[card], type);
	lv_label_set_text_fmt(ram_manufac_labels[card], "Manufacturer: %s", manufac);
	lv_label_set_text_fmt(ram_speed_labels[card], "Speed: %s", speed);
	lv_label_set_text(ram_part_labels[card], part);
}



void ui_clean_cpu_cores_grid(void) {
	lv_obj_clean(cpu_cores_scroll_box);
	memset(core_bars, 0, sizeof(core_bars));
	memset(core_val_labels, 0, sizeof(core_val_labels));
	memset(core_clock_val_labels, 0, sizeof(core_clock_val_labels));
}

void ui_disks_cards_clean(void) {
	lv_obj_clean(tile_disks);
	
	memset(disks_cards, 0, sizeof(disks_cards));
	memset(disk_icons, 0, sizeof(disk_icons));
	memset(disk_name_labels, 0, sizeof(disk_name_labels));
	memset(disk_size_labels, 0, sizeof(disk_size_labels));
	memset(disk_label_labels, 0, sizeof(disk_label_labels));
	memset(disk_mnt_labels, 0, sizeof(disk_mnt_labels));
	memset(disk_perc_labels, 0, sizeof(disk_perc_labels));
	memset(disk_mnt_bars, 0, sizeof(disk_mnt_bars));
}

void ui_net_cards_clean(void) {
	lv_obj_clean(tile_network);

	memset(net_icons, 0, sizeof(net_icons));
	memset(net_ifname_labels, 0, sizeof(net_ifname_labels));
	memset(net_mac_labels, 0, sizeof(net_mac_labels));
	memset(net_stat_labels, 0, sizeof(net_stat_labels));
}

void ui_ram_cards_clean(void) {
	lv_obj_clean(tile_ram_info);
	
	memset(ram_size_labels, 0, sizeof(ram_size_labels));
	memset(ram_type_labels, 0, sizeof(ram_type_labels));
	memset(ram_manufac_labels, 0, sizeof(ram_manufac_labels));
	memset(ram_speed_labels, 0, sizeof(ram_speed_labels));
	memset(ram_part_labels, 0, sizeof(ram_part_labels));
}