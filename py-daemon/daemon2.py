#!/usr/bin/env python3

import time
import serial
import threading


from control import VolumeControl
from sysinfo import SysInfo
from proto import Packer

PORT = '/dev/ttyACM0'
BAUDRATE = 115200

TLV_SYNC1 = 0x55
TLV_SYNC2 = 0xAA

def calc_crc8_le(data: bytes) -> int:
	crc = 0x00
	for b in data:
		crc ^= b
		for _ in range(8):
			if crc & 0x01:
				crc = (crc >> 1) ^ 0x8C
			else:
				crc >>= 1
	return crc


class SysMon_Daemon:
	def __init__(self, port, rate):
		self.port_dev = port
		self.port_rate = rate

		self.port_lock = threading.Lock()
		self.port = self.try_open_port(self.port_dev, self.port_rate)

		self.cpu_cores_usage_thread = None
		self.rx_thread = None
		self.stop_event = threading.Event()
		self.cores_usage = None

		self.last_slow_time = 0.0
		self.slow_interval = 60.0
		self.tx = 0
		self.rx = 0

		self.volcontrol = VolumeControl()

	def try_open_port(self, port, rate):
		try:
			# Небольшой timeout=0.2 нужен, чтобы поток чтения не зависал намертво при закрытии
			ser = serial.Serial(port, rate, timeout=0.2, write_timeout=1)
			print(f"\n[+] Подключено к {port}")
			self.last_slow_time = 0.0
			return ser
		except (serial.SerialException, OSError):
			print(".", end="", flush=True)
			return None

	def close_port(self):
		with self.port_lock:
			if self.port:
				try:
					self.port.close()
				except Exception:
					pass
				self.port = None

	def handle_tlv_packet(self, tag: int, payload: bytes):
		if len(payload) >= 1:
			cmd = payload[0]
			if tag == 0x01:
				if cmd == 0x01:
					self.volcontrol.change_volume(-5)
				if cmd == 0x02:
					self.volcontrol.change_volume(+5)
				if cmd == 0x03:
					self.volcontrol.toggle_mute()

	def rx_loop(self):
		"""Фоновый поток чтения и разбора TLV-пакетов из порта"""
		def run():
			rx_buf = bytearray()

			while not self.stop_event.is_set():
				ser = self.port
				if not ser or not ser.is_open:
					rx_buf.clear()
					self.stop_event.wait(0.5)
					continue

				try:
					# Читаем всё, что пришло в буфер ОС (или ждём до timeout=0.2с хотя бы 1 байт)
					waiting = ser.in_waiting
					chunk = ser.read(waiting if waiting > 0 else 1)
				except (serial.SerialException, OSError) as e:
					print(f"\n[!] Ошибка чтения порта: {e}")
					self.close_port()
					rx_buf.clear()
					continue

				if not chunk:
					continue

				self.rx += len(chunk)
				rx_buf.extend(chunk)

				# Разбираем все целые TLV-пакеты в буфере
				while len(rx_buf) >= 6:  # TLV_MIN_BYTES = 6
					# Ищем sync-байты 0x55 0xAA
					if rx_buf[0] != TLV_SYNC1 or rx_buf[1] != TLV_SYNC2:
						del rx_buf[0]
						continue

					tag = rx_buf[2]
					payload_len = (rx_buf[3] << 8) | rx_buf[4]
					total_len = 6 + payload_len

					# Защита от битой длины (если мусор в потоке совпал с 0x55 0xAA)
					if payload_len > 1024:
						del rx_buf[0]
						continue

					# Ждем, пока доедут остальные байты пакета
					if len(rx_buf) < total_len:
						break

					pkt = bytes(rx_buf[:total_len])
					del rx_buf[:total_len]

					# Проверяем CRC8 (считается по всему пакету до последнего байта)
					expected_crc = pkt[-1]
					actual_crc = calc_crc8_le(pkt[:-1])

					if expected_crc == actual_crc:
						payload = pkt[5:-1]
						self.handle_tlv_packet(tag, payload)
					else:
						print(f"[!] Ошибка CRC: ждали 0x{expected_crc:02X}, получили 0x{actual_crc:02X}")

		self.rx_thread = threading.Thread(target=run, daemon=True)
		self.rx_thread.start()

	def cores_usage_loop(self):
		def run():
			while not self.stop_event.is_set():
				self.cores_usage = SysInfo.get_cpu_cores_usage()
				self.stop_event.wait(1.0)

		self.cpu_cores_usage_thread = threading.Thread(target=run, daemon=True)
		self.cpu_cores_usage_thread.start()

	def make_packet(self) -> bytes:
		now = time.monotonic()
		slow_send = (now - self.last_slow_time) >= self.slow_interval
		packet = bytearray()

		cpu_info = Packer.pack_processor_info(
			cpu_name=SysInfo.get_cpu_name(),
			usage=SysInfo.get_cpu_usage(),
			cores_usage=self.cores_usage or SysInfo.get_cpu_cores_usage(),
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
		if cpu_info:
			packet.extend(cpu_info)
		if temp_info:
			packet.extend(temp_info)
		if ram_stats:
			packet.extend(ram_stats)
		if disks_info:
			packet.extend(disks_info)
		if net_info:
			packet.extend(net_info)

		if slow_send:
			self.last_slow_time = now

			baseboard_manufacturer = SysInfo.dmidecode('-s baseboard-manufacturer')
			baseboard_product_name = SysInfo.dmidecode('-s baseboard-product-name')
			baseboard_version = SysInfo.dmidecode('-s baseboard-version')
			whoami = SysInfo.whoami()
			hostname = SysInfo.hostname()
			arch = SysInfo.get_arch()
			route_info = SysInfo.get_route_info()
			local_ip = '127.0.0.1 (lo)'
			memory = SysInfo.get_mem()
			system_disk = SysInfo._run_cmd('findmnt -n -o SOURCE /').split('/')[-1]

			if route_info:
				gateway, ifname, ip = route_info
				local_ip = f'{ip} ({ifname})'

			pc_info = Packer.pack_computer_info2([
				(b"\xEF\x80\x93", "SYSTEM & HARDWARE", {
					'host': f'{whoami}@{hostname} ({arch})',
					'os': SysInfo.get_os_name(),
					'kernel': SysInfo.get_kernel_version(),
					'main': f'{baseboard_manufacturer} {baseboard_product_name} ({baseboard_version})',
					'root drive': system_disk,
					'ram': memory['total'],
					'cpu': SysInfo.get_cpu_name(),
					'gpu': SysInfo.get_gpu_name(),
				}),
				(b"\xEF\x8a\x87", "SERIAL LINK", {
					'port': PORT,
					'baud': BAUDRATE,
					'rx': self.tx,
					'tx': self.rx
				}),
				(b"\xEF\x80\x95", "SESSION & NETWORK", {
					'uptime': SysInfo.uptime(),
					'local ip': local_ip,
					'load avg': SysInfo.load_avg(),
				}),
			])
			packet.extend(pc_info)

		return bytes(packet)

	def main_loop(self, delay: int = 1):
		self.cores_usage_loop()
		self.rx_loop()  # Запускаем слушатель порта

		while not self.stop_event.is_set():
			if self.port and self.port.is_open:
				packet = self.make_packet()

				try:
					with self.port_lock:
						if self.port and self.port.is_open:
							self.port.write(packet)
							self.tx += len(packet)
				except (serial.SerialException, serial.SerialTimeoutException, OSError) as e:
					print(f"\n[!] Связь потеряна: {e}")
					self.close_port()
					self.stop_event.wait(2.0)
					continue
			else:
				new_port = self.try_open_port(self.port_dev, self.port_rate)
				if new_port:
					with self.port_lock:
						self.port = new_port
				else:
					self.stop_event.wait(2.0)
					continue

			self.stop_event.wait(delay)

	def shutdown(self):
		self.stop_event.set()
		if self.rx_thread and self.rx_thread.is_alive():
			self.rx_thread.join(timeout=1.0)
		if self.cpu_cores_usage_thread and self.cpu_cores_usage_thread.is_alive():
			self.cpu_cores_usage_thread.join(timeout=1.0)
		self.close_port()


if __name__ == "__main__":
	sysmon = SysMon_Daemon(PORT, BAUDRATE)
	try:
		sysmon.main_loop()
	except KeyboardInterrupt:
		print("\nControl-C^")
	finally:
		sysmon.shutdown()
