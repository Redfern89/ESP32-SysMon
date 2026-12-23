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

#if defined(BOARD_ILI9488_SPI)
    #define PIN_NUM_SCLK     12
    #define PIN_NUM_MOSI     11
    #define PIN_NUM_MISO     17
    #define PIN_NUM_CS       10
    #define PIN_NUM_DC       9
    #define PIN_NUM_RST      14
    #define PIN_NUM_BK_LIGHT 13

    #define LCD_HOST         SPI2_HOST
    #define LCD_H_RES        480
    #define LCD_V_RES        320
    #define LCD_BUF_LINES    40

    #define TOUCH_CS_PIN     GPIO_NUM_21
    #define TOUCH_IRQ_PIN    GPIO_NUM_NC

    #define LVGL_TASK_STACK  12228
#elif defined(BOARD_JC4827W543_HMI)
    #define PIN_NUM_SCLK     12
    #define PIN_NUM_MOSI     11
    #define PIN_NUM_MISO     17
    #define PIN_NUM_CS       10
    #define PIN_NUM_DC       9
    #define PIN_NUM_RST      14
    #define PIN_NUM_BK_LIGHT 13

    #define LCD_HOST         SPI2_HOST
    #define LCD_H_RES        480
    #define LCD_V_RES        320
    #define LCD_BUF_LINES    40

    #define TOUCH_CS_PIN     GPIO_NUM_21
    #define TOUCH_IRQ_PIN    GPIO_NUM_NC

    #define LVGL_TASK_STACK  12228
#else
    #error "Board is not defined!"
#endif

extern void init_usb_serial(void);
extern lv_disp_t *init_display(void);
extern void xpt2046_touch_init(lv_display_t *disp);
extern void set_esp32_rtc_time(time_t unix_ts);
extern void get_esp32_rtx_time(char *buf, const char *fmt, size_t len);

#endif /* HARDWARE_H_ */