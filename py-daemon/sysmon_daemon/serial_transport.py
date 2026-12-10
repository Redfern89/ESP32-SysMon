"""Small, synchronized wrapper around the pyserial connection."""

from __future__ import annotations

import threading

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
                    self.device, self.baudrate, timeout=0.2, write_timeout=1
                )
            except (serial.SerialException, OSError):
                self._serial = None
                print(".", end="", flush=True)
                return False
        print(f"\n[+] Подключено к {self.device}")
        return True

    def read(self) -> bytes:
        with self._lock:
            if self._serial is None or not self._serial.is_open:
                return b""
            waiting = self._serial.in_waiting
            return self._serial.read(waiting if waiting > 0 else 1)

    def write(self, data: bytes) -> int:
        with self._lock:
            if self._serial is None or not self._serial.is_open:
                raise serial.SerialException("serial port is not open")
            return self._serial.write(data)

    def close(self) -> None:
        with self._lock:
            if self._serial is not None:
                try:
                    self._serial.close()
                except (serial.SerialException, OSError):
                    pass
                finally:
                    self._serial = None
