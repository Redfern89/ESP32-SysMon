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
#ifndef GLOBULE_H_
#define GLOBULE_H_

#include <stdint.h>
#include <stddef.h>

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

typedef enum {
    TLV_SYNC1     = 0x55,
    TLV_SYNC2     = 0xAA,
    TLV_MIN_BYTES = 6
} tlv_packet_sync_t;

typedef enum {
    PCINFO_TAG       = 0x01,
    CPUINFO_TAG      = 0x02,
    RAM_STATS_TAG    = 0x03,
    TEMPERATURE_TAG  = 0x04,
    DISKS_TAG        = 0x05,
    NETWORK_TAG      = 0x06,
    RAMDMI_TAG       = 0x07,
	TIMESYNC_TAG     = 0x08
} tlv_tags_t;

// Идентификаторы команд для отправки по USB/Serial в py-daemon
typedef enum {
	CTRL_CMD_PREV      = 0x01,
	CTRL_CMD_PLAY      = 0x02,
	CTRL_CMD_STOP      = 0x03,
	CTRL_CMD_PAUSE     = 0x04,
	CTRL_CMD_NEXT      = 0x05,
	
	CTRL_CMD_VOL_DOWN  = 0x06,
	CTRL_CMD_VOL_UP    = 0x07,
	CTRL_CMD_VOL_MUTE  = 0x08
} ctrl_cmd_t;

typedef struct {
	int64_t timestamp;
} time_info_t;

typedef struct {
	ctrl_cmd_t cmd;
	uint8_t tag;
	uint8_t payload;
} ctrl_map_t;

typedef struct {
	char key[STR_LENGTH];
	char val[STR_LENGTH];
} pc_info_key_val_entry_t;

typedef struct {
	pc_info_key_val_entry_t pc_info_key_val_entries[10];
	char info_title[STR_LENGTH];
	uint8_t count;
} pc_info_entry_t;

typedef struct {
	pc_info_entry_t pc_info_entry[10];
	uint8_t count;
} new_pc_info_t;

typedef struct {
	uint8_t usage;
	uint16_t clock;
} cpu_core_entry_t;

typedef struct {
	char cpu_name[STR_LENGTH];
	uint8_t total_usage;
	uint8_t cores_count;
	cpu_core_entry_t cpu_core[MAX_CPU_CORES];
} cpu_info_t;

typedef struct {
	uint64_t total;
	uint64_t free;
	uint64_t avail;
	uint64_t used;
	uint8_t usage;
} ram_stats_t;

typedef struct {
	char size[STR_LENGTH];
	char manufacturer[STR_LENGTH];
	char part_number[STR_LENGTH];
	char speed[STR_LENGTH];
	char type[STR_LENGTH];	
} ram_entry_t;

typedef struct {
	ram_entry_t ram_module[MAX_RAM_MODULES];
	uint8_t count;
} ram_info_t;

typedef struct {
	char temp_label[STR_LENGTH];
	uint32_t temp_input;
	uint32_t temp_max;
	uint8_t temp_value;
} temp_sensor_values_entry_t;

typedef struct {
	char sensor_name[STR_LENGTH];
	temp_sensor_values_entry_t sensor_values[MAX_TEMP_SENSORS];
	uint8_t count;
} temp_sensor_entry_t;

typedef struct {
	temp_sensor_entry_t temp_sensor[MAX_TEMP_SENSORS];
	uint8_t count;
} temp_info_t;

typedef struct {
	uint8_t flags;
	bool is_rota_flag;
	bool is_hotplug_flag;
	char dev_name[STR_LENGTH];
	char mnt[STR_LENGTH];
	char label[STR_LENGTH];
	uint64_t total;
	uint64_t used;
	uint64_t avail;
	uint8_t usage;
	uint64_t r_rate;
	uint64_t w_rate;
} disk_entry_t;

typedef struct {
	disk_entry_t items[MAX_DISKS];
	uint8_t count;
} disk_info_t;


typedef enum {
	NET_DEV_TYPE_ETH = 0,
	NET_DEV_TYPE_TUN = 1,
	NET_DEV_TYPE_TAP = 2,
	NET_DEV_TYPE_WIFI = 3
} net_dev_type_t;

typedef struct {
	char ssid[STR_LENGTH];
	int8_t signal;
} wifi_info_t;

typedef struct {
	bool state;
	net_dev_type_t type;
	char ifname[STR_LENGTH];
	uint8_t mac[6];
	uint8_t ipv4[4];
	uint64_t rx;
	uint64_t tx;
	uint64_t rx_speed;
	uint64_t tx_speed;
	wifi_info_t wifi_info;
} net_entry_t;

typedef struct {
	net_entry_t net_dev[MAX_NETWORK_DEV];
	uint8_t count;
} net_info_t;


#define IS_ROTA         0
#define IS_HOTPLUG      1

#endif /* GLOBULE_H_ */