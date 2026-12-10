"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html

Runtime configuration for the serial daemon.
"""

SERIAL_PORT = "/dev/ttyACM0"
BAUDRATE = 115200

TLV_SYNC1 = 0x55
TLV_SYNC2 = 0xAA
MAX_PAYLOAD_SIZE = 1024
SLOW_PACKET_INTERVAL = 60.0
