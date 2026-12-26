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

#define LCD_H_RES            480
#define LCD_V_RES            320
#define LCD_BUF_LINES        40
#define LVGL_TASK_STACK      12'228

#if defined(BOARD_ILI9488_SPI)
    #define PIN_NUM_SCLK     GPIO_NUM_12
    #define PIN_NUM_MOSI     GPIO_NUM_11
    #define PIN_NUM_MISO     GPIO_NUM_17
    #define PIN_NUM_CS       GPIO_NUM_10
    #define PIN_NUM_DC       GPIO_NUM_9
    #define PIN_NUM_RST      GPIO_NUM_14
    #define PIN_NUM_BK_LIGHT GPIO_NUM_13

    #define LCD_HOST         SPI2_HOST
    #define TOUCH_CS_PIN     GPIO_NUM_21
    #define TOUCH_IRQ_PIN    GPIO_NUM_NC
#elif defined(BOARD_ILI9488_i80)
    #define PIN_LCD_D0       GPIO_NUM_1
    #define PIN_LCD_D1       GPIO_NUM_2
    #define PIN_LCD_D2       GPIO_NUM_4
    #define PIN_LCD_D3       GPIO_NUM_5
    #define PIN_LCD_D4       GPIO_NUM_6
    #define PIN_LCD_D5       GPIO_NUM_7
    #define PIN_LCD_D6       GPIO_NUM_15
    #define PIN_LCD_D7       GPIO_NUM_16
    #define PIN_LCD_WR       GPIO_NUM_17
    #define PIN_LCD_RS       GPIO_NUM_18
    #define PIN_LCD_CS       GPIO_NUM_8
    #define PIN_LCD_RST      GPIO_NUM_9

    #define PIN_NUM_SCLK     GPIO_NUM_12
    #define PIN_NUM_MOSI     GPIO_NUM_11
    #define PIN_NUM_MISO     GPIO_NUM_13
    #define TOUCH_CS_PIN     GPIO_NUM_10
    #define TOUCH_IRQ_PIN    GPIO_NUM_14
#else
    #error "Board is not defined!"
#endif

extern void init_usb_serial(void);
extern lv_disp_t *init_display(void);
extern void xpt2046_touch_init(lv_display_t *disp);
extern void set_esp32_rtc_time(time_t unix_ts);
extern void get_esp32_rtx_time(char *buf, const char *fmt, size_t len);

#endif /* HARDWARE_H_ */