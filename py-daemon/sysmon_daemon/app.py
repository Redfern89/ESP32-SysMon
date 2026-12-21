"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html

Application orchestration for collecting and sending host telemetry.
"""

from __future__ import annotations

import threading
import time

from control import SoundControl
from proto import Packer
from sysinfo import SysInfo

from .config import BAUDRATE, SERIAL_PORT, SLOW_PACKET_INTERVAL
from .serial_protocol import TLVStreamDecoder
from .serial_transport import SerialTransport


class SysMonDaemon:
    def __init__(self, port: str = SERIAL_PORT, rate: int = BAUDRATE) -> None:
        self.transport = SerialTransport(port, rate)
        self.stop_event = threading.Event()
        self.rx_thread: threading.Thread | None = None
        self.cpu_thread: threading.Thread | None = None
        self.internet_connection_thread: threading.Thread | None = None
        self.cores_usage: list[int] | None = None
        self.last_slow_time = 0.0
        self.slow_interval = SLOW_PACKET_INTERVAL
        self.tx = 0
        self.rx = 0
        self.internet_connection = False
        self.volcontrol = SoundControl()

    def handle_tlv_packet(self, tag: int, payload: bytes) -> None:
        if tag not in [0x01, 0x02] or not payload:
            return

        command = payload[0]

        if tag == 0x01:
            if command == 0x01:
                self.volcontrol.down()
            elif command == 0x02:
                self.volcontrol.up()
            elif command == 0x03:
                self.volcontrol.mute()

        if tag == 0x02:
            if command == 0x01:
                self.volcontrol.prev()
            if command == 0x02:
                self.volcontrol.play()
            if command == 0x03:
                self.volcontrol.stop()
            if command == 0x04:
                self.volcontrol.pause()
            if command == 0x05:
                self.volcontrol.next()

    def _receive_loop(self) -> None:
        decoder = TLVStreamDecoder()
        while not self.stop_event.is_set():
            if not self.transport.is_open:
                decoder.reset()
                self.stop_event.wait(0.5)
                continue
            try:
                chunk = self.transport.read()
            except (serial_error_types()) as error:
                print(f"\n[!] Ошибка чтения порта: {error}")
                self.transport.close()
                decoder.reset()
                continue
            if not chunk:
                continue
            self.rx += len(chunk)
            packets, crc_errors = decoder.feed(chunk)
            for _ in range(crc_errors):
                print("[!] Ошибка CRC в принятом пакете")
            for tag, payload in packets:
                self.handle_tlv_packet(tag, payload)

    def _cpu_usage_loop(self) -> None:
        while not self.stop_event.is_set():
            self.cores_usage = SysInfo.get_cpu_cores_usage()
            self.stop_event.wait(1.0)

    def _internet_connection_check(self):
        while not self.stop_event.is_set():
            status = SysInfo.check_internet(timeout=1.0)
            if status != self.internet_connection:
                self.internet_connection = status
                self.last_slow_time = 0.0
            self.stop_event.wait(1.0)

    def _start_workers(self) -> None:
        self.cpu_thread = threading.Thread(target=self._cpu_usage_loop, daemon=True)
        self.rx_thread = threading.Thread(target=self._receive_loop, daemon=True)
        self.internet_connection_thread = threading.Thread(target=self._internet_connection_check, daemon=True)
        self.cpu_thread.start()
        self.rx_thread.start()
        self.internet_connection_thread.start()

    def make_packet(self) -> bytes:
        now = time.monotonic()
        slow_send = now - self.last_slow_time >= self.slow_interval
        packet = bytearray()

        frames = (
            Packer.pack_processor_info(
                cpu_name=SysInfo.get_cpu_name(),
                usage=SysInfo.get_cpu_usage(),
                cores_usage=self.cores_usage or SysInfo.get_cpu_cores_usage() or [],
                clocks=SysInfo.get_cpu_clocks() or [],
            ),
            Packer.pack_temp_sensors(data=SysInfo.get_temp_sensors() or []),
            Packer.pack_ram_stats(data=SysInfo.get_mem()) if SysInfo.get_mem() else None,
            Packer.pack_block_devices(data=SysInfo.get_block_devices()),
            Packer.pack_net_devices(data=SysInfo.get_net_devices()),
        )
        for frame in frames:
            if frame:
                packet.extend(frame)

        if slow_send:
            self.last_slow_time = now
            memory = SysInfo.get_mem() or {"total": 0}
            timestamp = Packer.pack_time_stamp(int(time.time()))
            route_info = SysInfo.get_route_info()
            local_ip = "127.0.0.1 (lo)"
            if route_info:
                _, ifname, ip = route_info
                local_ip = f"{ip} ({ifname})"
            root_source = SysInfo._run_cmd("findmnt -n -o SOURCE /") or "unknown"
            system_disk = root_source.split("/")[-1]
            cards = [
                (b"\xEF\x80\x93", "SYSTEM & HARDWARE", {
                    "host": f"{SysInfo.whoami()}@{SysInfo.hostname()} ({SysInfo.get_arch()})",
                    "os": SysInfo.get_os_name(),
                    "kernel": SysInfo.get_kernel_version(),
                    "internet": "Yes" if self.internet_connection else "No",
                    "main": " ".join(filter(None, (
                        SysInfo.dmidecode("-s baseboard-manufacturer"),
                        SysInfo.dmidecode("-s baseboard-product-name"),
                    ))),
                    "root drive": system_disk,
                    "ram": memory["total"],
                    "cpu": SysInfo.get_cpu_name(),
                    "gpu": SysInfo.get_gpu_name(),
                }),
                (b"\xEF\x8a\x87", "SERIAL LINK", {
                    "port": SERIAL_PORT,
                    "baud": BAUDRATE,
                    "rx": self.rx,
                    "tx": self.tx,
                }),
                (b"\xEF\x80\x95", "SESSION & NETWORK", {
                    "uptime": SysInfo.uptime(),
                    "local ip": local_ip,
                    "load avg": SysInfo.load_avg(),
                }),
            ]
            packet.extend(timestamp)
            packet.extend(Packer.pack_computer_info2(cards))
        return bytes(packet)

    def run(self, delay: float = 1.0) -> None:
        self._start_workers()
        while not self.stop_event.is_set():
            if not self.transport.is_open:
                if not self.transport.connect():
                    self.stop_event.wait(2.0)
                    continue
                self.last_slow_time = 0.0
            try:
                packet = self.make_packet()
                self.tx += self.transport.write(packet)
            except (serial_error_types()) as error:
                print(f"\n[!] Связь потеряна: {error}")
                self.transport.close()
                self.stop_event.wait(2.0)
                continue
            self.stop_event.wait(delay)

    def shutdown(self) -> None:
        self.stop_event.set()
        for worker in (self.rx_thread, self.cpu_thread, self.internet_connection_thread):
            if worker and worker.is_alive():
                worker.join(timeout=1.0)
        self.transport.close()
        self.volcontrol.close()


def serial_error_types():
    # Kept local so importing the package does not expose pyserial symbols.
    import serial

    return (serial.SerialException, serial.SerialTimeoutException, OSError)
