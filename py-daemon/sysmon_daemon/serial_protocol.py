"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html

Serial framing helpers, independent of the daemon lifecycle.
"""

from __future__ import annotations


class TLVStreamDecoder:
    """Incrementally decode ``sync/tag/length/payload/crc`` frames."""

    def __init__(self, max_payload_size: int = 1024) -> None:
        self._buffer = bytearray()
        self._max_payload_size = max_payload_size

    @staticmethod
    def calc_crc8(data: bytes) -> int:
        crc = 0
        for byte in data:
            crc ^= byte
            for _ in range(8):
                crc = (crc >> 1) ^ 0x8C if crc & 1 else crc >> 1
        return crc

    def reset(self) -> None:
        self._buffer.clear()

    def feed(self, data: bytes) -> tuple[list[tuple[int, bytes]], int]:
        """Return decoded (tag, payload) packets and the number of bad CRCs."""
        self._buffer.extend(data)
        packets: list[tuple[int, bytes]] = []
        crc_errors = 0

        while len(self._buffer) >= 6:
            if self._buffer[0] != 0x55 or self._buffer[1] != 0xAA:
                del self._buffer[0]
                continue

            tag = self._buffer[2]
            payload_size = (self._buffer[3] << 8) | self._buffer[4]
            if payload_size > self._max_payload_size:
                del self._buffer[0]
                continue

            frame_size = 6 + payload_size
            if len(self._buffer) < frame_size:
                break

            frame = bytes(self._buffer[:frame_size])
            del self._buffer[:frame_size]
            if self.calc_crc8(frame[:-1]) != frame[-1]:
                crc_errors += 1
                continue
            packets.append((tag, frame[5:-1]))

        return packets, crc_errors
