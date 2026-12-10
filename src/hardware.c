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
#include "hardware.h"

void init_usb_serial(void) {
	usb_serial_jtag_driver_config_t usb_config = {
		.rx_buffer_size = 1024,
		.tx_buffer_size = 1024,
	};
	ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_config));
	
	// Переключаем консоль на драйвер, чтобы ESP_LOGI продолжал работать
	usb_serial_jtag_vfs_use_driver();
}

lv_disp_t *init_display(void) {
	gpio_config_t bk_gpio_config = {
		.mode = GPIO_MODE_OUTPUT,
		.pin_bit_mask = 1ULL << PIN_NUM_BK_LIGHT
	};
	ESP_ERROR_CHECK(gpio_config(&bk_gpio_config));
	gpio_set_level(PIN_NUM_BK_LIGHT, 1);

	// 2. Инициализация SPI (увеличили max_transfer_sz на * 3 для RGB666!)
	spi_bus_config_t buscfg = {
		.sclk_io_num = PIN_NUM_SCLK,
		.mosi_io_num = PIN_NUM_MOSI,
		.miso_io_num = PIN_NUM_MISO,
		.quadwp_io_num = -1,
		.quadhd_io_num = -1,
		.max_transfer_sz = LCD_H_RES * LCD_BUF_LINES * 3,
	};
	ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &buscfg, SPI_DMA_CH_AUTO));

	esp_lcd_panel_io_handle_t io_handle = NULL;
	esp_lcd_panel_io_spi_config_t io_config = {
		.dc_gpio_num = PIN_NUM_DC,
		.cs_gpio_num = PIN_NUM_CS,
		.pclk_hz = 70 * 1000 * 1000, 
		.lcd_cmd_bits = 8,
		.lcd_param_bits = 8,
		.spi_mode = 0,
		.trans_queue_depth = 10,
	};
	ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_config, &io_handle));

	// 3. Драйвер ILI9488 (без ручного swap_xy, этим займется LVGL)
	esp_lcd_panel_handle_t panel_handle = NULL;
	esp_lcd_panel_dev_config_t panel_config = {
		.reset_gpio_num = PIN_NUM_RST,
		.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
		.bits_per_pixel = 18,
	};
	ESP_ERROR_CHECK(esp_lcd_new_panel_ili9488(io_handle, &panel_config, LCD_H_RES * LCD_BUF_LINES, &panel_handle));
	ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
	ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
	ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));

	// 4. Инициализация LVGL с правильным альбомным поворотом 480x320
	const lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
	ESP_ERROR_CHECK(lvgl_port_init(&lvgl_cfg));

	const lvgl_port_display_cfg_t disp_cfg = {
		.io_handle = io_handle,
		.panel_handle = panel_handle,
		.buffer_size = LCD_H_RES * LCD_BUF_LINES,
		.double_buffer = true,
		.hres = LCD_H_RES,
		.vres = LCD_V_RES,
		.monochrome = false,
		.color_format = LV_COLOR_FORMAT_RGB565,
		.rotation = {
			.swap_xy = true,
			.mirror_x = true,
			.mirror_y = false,
		},
		.flags = {
			.buff_dma = true,
		}
	};
	//lv_disp_t *disp = lvgl_port_add_disp(&disp_cfg);
    return lvgl_port_add_disp(&disp_cfg);
}

void xpt2046_touch_init(lv_display_t *disp) {
    esp_lcd_panel_io_handle_t tp_io_handle = NULL;
    esp_lcd_panel_io_spi_config_t tp_io_config = ESP_LCD_TOUCH_IO_SPI_XPT2046_CONFIG(TOUCH_CS_PIN);

	tp_io_config.pclk_hz = 1 * 1000 * 1000;
    
    // Подключаем XPT2046 к уже инициализированной шине SPI2_HOST
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST, &tp_io_config, &tp_io_handle));

    esp_lcd_touch_config_t tp_cfg = {
        .x_max = 320, // Физическое разрешение матрицы ILI9488 (до поворота)
        .y_max = 480,
        .rst_gpio_num = GPIO_NUM_NC,
        .int_gpio_num = TOUCH_IRQ_PIN,
        .flags = {
            // Настрой под ориентацию своего экрана, чтобы координаты тача совпали с картинкой!
            .swap_xy = 1,
            .mirror_x = 1,
            .mirror_y = 1,
        },
    };

    esp_lcd_touch_handle_t tp = NULL;
    ESP_ERROR_CHECK(esp_lcd_touch_new_spi_xpt2046(tp_io_handle, &tp_cfg, &tp));

    // Регистрируем тачскрин в esp_lvgl_port — после этого кнопки < и > начнут нажиматься сами!
    const lvgl_port_touch_cfg_t touch_cfg = {
        .disp = disp,
        .handle = tp,
    };
    lvgl_port_add_touch(&touch_cfg);

}