#ifndef GLOBULE_H_
#define GLOBULE_H_

#define UART_PORT_NUM    UART_NUM_0
#define UART_BAUD_RATE   115200
#define BUF_SIZE         1024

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

#define RX_TIMEOUT       5000000
#define RX_BUFFER_SIZE   1024
#define STR_LENGTH       128
#define MAX_CPU_CORES    32
#define MAX_DISKS        8
#define MAX_TEMP_SENSORS 8
#define MAX_NETWORK_DEV  8
#define MAX_RAM_MODULES  24

#define TLV_SYNC1           0x55
#define TLV_SYNC2           0xAA
#define TLV_MIN_BYTES       6
#define TLV_PCINFO_TAG      0x01
#define TLV_CPUINFO_TAG     0x02
#define TLV_RAM_STATS_TAG   0x03
#define TLV_TEMP_INFO_TAG   0x04
#define TLV_DISKS_INFO_TAG  0x05
#define TLV_NET_INFO_TAG    0x06
#define TLV_RAM_INFO_TAG    0x07

#define IS_ROTA         0
#define IS_HOTPLUG      1

#define NET_DEV_TYPE_ETH  0
#define NET_DEV_TYPE_TUN  1
#define NET_DEV_TYPE_TAP  2
#define NET_DEV_TYPE_WIFI 3

#endif /* GLOBULE_H_ */