#ifndef PTOTO_H_
#define PTOTO_H_

#include "globule.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "esp_crc.h"
#include "esp_log.h"
#include "misc.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"

#define SYNC1_IDX    0
#define SYNC2_IDX    1
#define TAG_IDX      2
#define TAG_LEN_IDX1 3
#define TAG_LEN_IDX2 4
#define PAYLOAD_IDX  5

typedef struct {
	uint8_t tag;
	uint16_t len;
	const uint8_t *val;
	uint8_t crc8;
} tlv_packet_t;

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
	char whoami[STR_LENGTH];
	char hostname[STR_LENGTH];
	char os_name[STR_LENGTH];
	char uptime[STR_LENGTH];
	char load_avg[STR_LENGTH];
	char kernel_version[STR_LENGTH];
} pc_info_t;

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
} disk_entry_t;

typedef struct {
	disk_entry_t items[MAX_DISKS];
	uint8_t count;
} disk_info_t;

typedef struct {
	bool state;
	uint8_t type;
	char ifname[STR_LENGTH];
	uint8_t mac[6];
	uint8_t ipv4[4];
	uint64_t rx;
	uint64_t tx;
	char ssid[STR_LENGTH];
	uint8_t signal; // Протокол не отсылает отрицательных чисел, минус просто срезается еще в начале
} net_entry_t;

typedef struct {
	net_entry_t net_dev[MAX_NETWORK_DEV];
	uint8_t count;
} net_info_t;

/* Proto functions */
extern bool read_usb_data(uint8_t **rx_buffer, size_t **rx_position);
extern bool parse_tlv(uint8_t *buf, size_t *pos, tlv_packet_t *data);
extern void tlv_next(uint8_t *buf, size_t *pos, const tlv_packet_t *data);

/* Copy functions */
extern bool tlv_read_bool_entry(const tlv_packet_t *pkt, size_t *offset, bool *out);
extern bool tlv_read_u8_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t *out);
extern bool tlv_read_u16_entry(const tlv_packet_t *pkt, size_t *offset, uint16_t *out);
extern bool tlv_read_u32_entry(const tlv_packet_t *pkt, size_t *offset, uint32_t *out);
extern bool tlv_read_u64_entry(const tlv_packet_t *pkt, size_t *offset, uint64_t *out);
extern bool tlv_copy_str_entry(const tlv_packet_t *pkt, size_t *offset, char *dst, size_t dst_size);
extern bool tlv_copy_mac_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t mac[6]);
extern bool tlv_copy_ip_entry(const tlv_packet_t *pkt, size_t *offset, uint8_t ip[4]);

/* Parser functions*/
extern bool parse_pc_info2(const tlv_packet_t *pkt, new_pc_info_t *data);
extern bool parse_pc_info(const tlv_packet_t *pkt, pc_info_t *data);
extern bool parse_cpu_info(const tlv_packet_t *pkt, cpu_info_t *data);
extern bool parse_ram_stats(const tlv_packet_t *pkt, ram_stats_t *data);
extern bool parse_ram_info(const tlv_packet_t *pkt, ram_info_t *data);
extern bool parse_temp_info(const tlv_packet_t *pkt, temp_info_t *data);
extern bool parse_disks_info(const tlv_packet_t *pkt, disk_info_t *data);
extern bool parse_net_info(const tlv_packet_t *pkt, net_info_t *data);

#endif /* PTOTO_H_ */