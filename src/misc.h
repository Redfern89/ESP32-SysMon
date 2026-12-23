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
#ifndef MISC_H_
#define MISC_H_

#include <stdio.h>
#include <string.h>

extern void format_bytes(uint64_t bytes, char *buf, size_t buf_size);
extern void format_speed(uint64_t bytes, char *buf, size_t buf_size);
extern void bin2mac(const uint8_t mac[6], char *buf, size_t buf_size);
extern void long2ip(const uint8_t ipv4[4], char *buf, size_t buf_size);
extern uint8_t calc_crc8_le(const uint8_t *data, size_t len);

#endif /* MISC_H_ */