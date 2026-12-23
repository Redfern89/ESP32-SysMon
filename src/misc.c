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
#include "misc.h"

uint8_t calc_crc8_le(const uint8_t *data, size_t len) {
    uint8_t crc = 0x00;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x01) {
                crc = (crc >> 1) ^ 0x8C;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

void format_bytes(uint64_t bytes, char *buf, size_t buf_size) {
    const char *units[] = {"B", "KB", "MB", "GB", "TB", "PB"};
    const size_t max_unit = sizeof(units) / sizeof(units[0]) - 1;

    double val = (double)bytes;
    size_t unit_idx = 0;

    while (val >= 1024.0 && unit_idx < max_unit) {
        val /= 1024.0;
        unit_idx++;
    }

    if (unit_idx == 0) {
        snprintf(buf, buf_size, "%llu %s", (unsigned long long)bytes, units[unit_idx]);
    } else {
        snprintf(buf, buf_size, "%.2f %s", val, units[unit_idx]);
    }
}

void format_speed(uint64_t bytes, char *buf, size_t buf_size) {
    const char *units[] = {"b/s", "kb/s", "mb/s", "gb/s", "tb/s", "pb/s"};
    const size_t max_unit = sizeof(units) / sizeof(units[0]) - 1;

    double val = (double)bytes;
    size_t unit_idx = 0;

    while (val >= 1024.0 && unit_idx < max_unit) {
        val /= 1024.0;
        unit_idx++;
    }

    if (unit_idx == 0) {
        snprintf(buf, buf_size, "%llu %s", (unsigned long long)bytes, units[unit_idx]);
    } else {
        snprintf(buf, buf_size, "%.1f %s", val, units[unit_idx]);
    }
}

void bin2mac(const uint8_t mac[6], char *buf, size_t buf_size) {
    snprintf(buf, buf_size, "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

void long2ip(const uint8_t ipv4[4], char *buf, size_t buf_size) {
    snprintf(buf, buf_size, "%u.%u.%u.%u", ipv4[0], ipv4[1], ipv4[2], ipv4[3]);
}