#!/usr/bin/env python3

import time
import serial
import threading

from sysinfo import SysInfo
from proto import Packer

PORT = '/dev/ttyACM0'
BAUDRATE = 115200

class SysMon_Daemon:
	def __init__(self, port, rate):
		self.port_dev = port
		self.port_rate = rate
		
		self.port = self.try_open_port(self.port_dev, self.port_rate)
		self.cpu_cores_usage_thread = None
		self.stop_event = threading.Event()
		self.cores_usage = None

	def try_open_port(self, port, rate):
		try:
			ser = serial.Serial(port, rate, timeout=1, write_timeout=1)
			print(f"\n[+] Подключено к {port}")
			return ser
		except (serial.SerialException, OSError) as e:
			print(".", end="", flush=True)
			return None

	def close_port(self):
		if self.port:
			try:
				self.port.close()
			except Exception:
				pass
			self.port = None

	def cores_usage_loop(self):
		def run():
			while True:
				self.cores_usage = SysInfo.get_cpu_cores_usage()
				self.stop_event.wait(1.0)

		self.cpu_cores_usage_thread = threading.Thread(target=run, daemon=True)
		self.cpu_cores_usage_thread.start()

	def stop_cores_usage_loop(self):
		self.stop_event.set()
		if self.cpu_cores_usage_thread and self.cpu_cores_usage_thread.is_alive():
			self.cpu_cores_usage_thread.join(timeout=2.0)

	def make_packet(self) -> bytes:
		pc_info = Packer.pack_computer_info(
			whoami=SysInfo.whoami(),
			hostname=SysInfo.hostname(),
			os_name=SysInfo.get_os_name(),
			uptime=SysInfo.uptime(),
			load_avg=SysInfo.load_avg(),
			kernel_version=SysInfo.get_kernel_version()
		)
		cpu_info = Packer.pack_processor_info(
			cpu_name=SysInfo.get_cpu_name(),
			usage=SysInfo.get_cpu_usage(),
			cores_usage=SysInfo.get_cpu_cores_usage(),
			clocks=SysInfo.get_cpu_clocks()
		)
		temp_info = Packer.pack_temp_sensors(
			data=SysInfo.get_temp_sensors()
		)
		ram_stats = Packer.pack_ram_stats(
			data=SysInfo.get_mem()
		)
		disks_info = Packer.pack_block_devices(
			data=SysInfo.get_block_devices()
		)
		net_info = Packer.pack_net_devices(
			data=SysInfo.get_net_devices()
		)
		ram_info = Packer.pack_ram_info(
			data=SysInfo.get_ram_info()
		)
		return (
			pc_info +
			cpu_info +
			temp_info +
			ram_stats +
			disks_info +
			net_info +
			ram_info
		)

	def main_loop(self, delay: int = 1):
		self.cores_usage_loop()

		while not self.stop_event.is_set():
			if self.port and self.port.is_open:

				packet = self.make_packet()

				try:
					self.port.write(packet)
				except (serial.SerialException, serial.SerialTimeoutException, OSError) as e:
					print(f"[!] Связь потеряна: {e}")
					self.close_port()
					if not self.port:
						self.stop_event.wait(2.0)
						continue
			else:
				self.port = self.try_open_port(self.port_dev, self.port_rate)
				if not self.port:
					self.stop_event.wait(2.0) # Пауза перед следующей попыткой найти порт
					continue

			self.stop_event.wait(delay)

if __name__ == "__main__":
	sysmon = SysMon_Daemon(PORT, BAUDRATE)
	try:
		sysmon.main_loop()
	except KeyboardInterrupt:
		print("\nControl-C^")
	finally:
		sysmon.close_port()
