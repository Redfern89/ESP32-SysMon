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
#ifndef MAIN_H_
#define MAIN_H_

#include "globule.h"
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_ili9488.h"
#include "lvgl.h"
#include "esp_lcd_touch_xpt2046.h"
#include "esp_lvgl_port.h"
#include "esp_log.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_timer.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"

#include "hardware.h"
#include "ui.h"


#define CPU_NAME_TAG          0x01
#define HOSTNAME_TAG          0x02
#define MEM_STAT_TAG          0x04
#define CPU_USAGE_TAG         0x05
#define RAM_USAGE_TAG         0x06
#define TEMP_TAG              0x07
#define CPU_CORES_USAGE_TAG   0x08
#define BLOCK_DEVICES_TAG     0x09
#define NET_DEVICES_TAG       0x0A

#endif