"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html

Small, synchronized wrapper around the pyserial connection.
"""

from __future__ import annotations

import threading
import time
import serial

class SerialTransport:
    def __init__(self, device: str, baudrate: int) -> None:
        self.device = device
        self.baudrate = baudrate
        self._serial = None
        self._lock = threading.RLock()

    @property
    def is_open(self) -> bool:
        with self._lock:
            return self._serial is not None and self._serial.is_open

    def connect(self) -> bool:
        with self._lock:
            if self._serial is not None and self._serial.is_open:
                return True
            try:
                self._serial = serial.Serial(
                    self.device, self.baudrate, timeout=0.05, write_timeout=1
                )
            except (serial.SerialException, OSError):
                self._serial = None
                print(".", end="", flush=True)
                return False
        print(f"\n[+] Подключено к {self.device}")
        return True

    def read(self) -> bytes:
        ser = self._serial
        if ser is None or not ser.is_open:
            return b""
        waiting = ser.in_waiting
        if waiting <= 0:
            time.sleep(0.02)
            return b""
        return ser.read(waiting)

    def write(self, data: bytes) -> int:
        ser = self._serial
        if ser is None or not ser.is_open:
            raise serial.SerialException("serial port is not open")
        return ser.write(data)

    def close(self) -> None:
        with self._lock:
            if self._serial is not None:
                try:
                    self._serial.close()
                except (serial.SerialException, OSError):
                    pass
                finally:
                    self._serial = None
