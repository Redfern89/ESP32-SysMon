#ifndef HARDWARE_H_
#define HARDWARE_H_

#include "globule.h"
#include <sys/time.h>
#include "time.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_ili9488.h"
#include "lvgl.h"
#include "esp_lcd_touch_xpt2046.h"
#include "esp_lvgl_port.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"

extern void init_usb_serial(void);
extern lv_disp_t *init_display(void);
extern void xpt2046_touch_init(lv_display_t *disp);
extern void set_esp32_rtc_time(time_t unix_ts);
extern void get_esp32_rtx_time(char *buf, const char *fmt, size_t len);

#endif /* HARDWARE_H_ */