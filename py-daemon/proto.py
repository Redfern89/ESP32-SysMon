"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html
"""
import struct

class Packer:

	TLV_SYNC1          : int = 0x55                          # Байт синхронизации 1
	TLV_SYNC2          : int = 0xAA                          # Байт синхронизации 2
	TLV_PCINFO_TAG     : int = 0x01                          # Тег информауции о ПК
	TLV_CPUINFO_TAG    : int = 0x02                          # Тег информации о CPU
	TLV_RAM_STATS_TAG  : int = 0x03                          # Тег информации использования памяти
	TLV_TEMP_INFO_TAG  : int = 0x04                          # Тег информации о температурных датчиках
	TLV_DISKS_INFO_TAG : int = 0x05                          # Тег информации о смонтированных дисках
	TLV_NET_INFO_TAG   : int = 0x06                          # Тег информации о сетевых интерфейсах
	TLV_RAM_INFO_TAG   : int = 0x07                          # Тег информации о модулях памяти
	TLM_TIME_SYNC      : int = 0x08
	IP_EMPTY           : bytes = b"\x00\x00\x00\x00"         # 0.0.0.0
	MAC_EMPTY          : bytes = b"\x00\x00\x00\x00\x00\x00" # 00:00:00:00:00:00


	# ------------------------------------------
	# DATA LENGTH (uint16_t) | PAYLOAD (bytes) |
	# ------------------------------------------
	@classmethod
	def pack_str_easy(cls, value: str) -> bytes:
		enc_value = value.encode('utf-8', errors='ignore')
		return struct.pack(f">H{len(enc_value)}s", len(enc_value), enc_value)

	@classmethod
	def pack_str_icon(clas, icon: bytes, value: str) -> bytes:
		value = " " + value
		enc_value = icon + value.encode('utf-8', errors='ignore')
		return struct.pack(f">H{len(enc_value)}s", len(enc_value), enc_value) 

	@classmethod
	def calc_crc8(cls, data: bytes) -> int:
		crc = 0x00
		for byte in data:
			crc ^= byte
			for bit in range(8):
				if crc & 0x01:
					crc = (crc >> 1) ^ 0x8C
				else:
					crc >>= 1
		return crc

	# ---------------------------------------------------------------------------------------------------------------------------
	# MAGIC_SYNC1 (uint8_t) | MAGIC_SYNC2 (uint8_t) | TAG (uint8_t) | DATA LENGTH (uint16_t) | PAYLOAD (bytes) | CRC8 (uint8_t) |
	# ---------------------------------------------------------------------------------------------------------------------------
	@classmethod
	def pack_tlv(cls, tag: int, payload: bytes) -> bytes:
		frame = struct.pack(">BBBH", cls.TLV_SYNC1, cls.TLV_SYNC2, tag, len(payload)) + payload
		return frame + bytes([cls.calc_crc8(frame)])

	@classmethod
	def mac2bin(cls, mac: str) -> bytes:
		parts = mac.strip().replace('-', ':').split(':')
		
		if len(parts) != 6 or any(len(p) != 2 for p in parts):
			return cls.MAC_EMPTY

		try:
			return bytes.fromhex(''.join(parts))
		except ValueError:
			return cls.MAC_EMPTY

	@classmethod
	def ip2long(cls, ip: str) -> bytes:
		parts = ip.strip().split('.')
		
		if len(parts) != 4:
			return cls.IP_EMPTY
		try:
			octets = [int(p) for p in parts]
			if any(o < 0 or o > 255 for o in octets):
				return cls.IP_EMPTY

			return bytes(octets)
		except ValueError:
			return cls.IP_EMPTY

	@classmethod
	def pack_computer_info2(cls, cards: list[tuple[str, dict[str, str]]]) -> bytes:
		packet = bytearray()
		packet.extend(struct.pack(">B", len(cards)))

		for icon, title, card_dict in cards:
			packet.extend(cls.pack_str_icon(icon, str(title)))      # <-- Заголовок карточки
			packet.extend(struct.pack(">B", len(card_dict)))  # Количество строк
			for key, val in card_dict.items():
				packet.extend(cls.pack_str_easy(str(key).upper()))
				packet.extend(cls.pack_str_easy(str(val)))

		return cls.pack_tlv(cls.TLV_PCINFO_TAG, bytes(packet))

	@classmethod
	def pack_computer_info(cls, whoami: str, hostname: str, os_name: str, uptime: str, load_avg: str, kernel_version: str) -> bytes:
		packet = bytearray()
		packet.extend(cls.pack_str_easy(whoami))
		packet.extend(cls.pack_str_easy(hostname))
		packet.extend(cls.pack_str_easy(os_name))
		packet.extend(cls.pack_str_easy(uptime))
		packet.extend(cls.pack_str_easy(load_avg))
		packet.extend(cls.pack_str_easy(kernel_version))

		return cls.pack_tlv(cls.TLV_PCINFO_TAG, bytes(packet))

	@classmethod
	def pack_processor_info(cls, cpu_name: str, usage: int, cores_usage: list, clocks: list) -> bytes:
		packet = bytearray()
		packet.extend(cls.pack_str_easy(cpu_name))
		packet.extend(struct.pack(">B", usage))
		packet.extend(struct.pack(">B", len(cores_usage)))
		packet.extend(struct.pack(f">{len(cores_usage)}B", *cores_usage))
		packet.extend(struct.pack(f">{len(clocks)}H", *clocks))

		return cls.pack_tlv(cls.TLV_CPUINFO_TAG, bytes(packet))

	@classmethod
	def pack_ram_stats(cls, data: dict) -> bytes:
		packet = bytearray()
		packet.extend(struct.pack(">Q", data['total']))
		packet.extend(struct.pack(">Q", data['free']))
		packet.extend(struct.pack(">Q", data['avail']))

		return cls.pack_tlv(cls.TLV_RAM_STATS_TAG, bytes(packet))

	@classmethod
	def pack_ram_info(cls, data: list) -> bytes:
		packet = bytearray()

		for item in data:
			packet.extend(cls.pack_str_easy(item['size']))
			packet.extend(cls.pack_str_easy(item['manufacturer']))
			packet.extend(cls.pack_str_easy(item['part_number']))
			packet.extend(cls.pack_str_easy(item['speed']))
			packet.extend(cls.pack_str_easy(item['type']))

		return cls.pack_tlv(cls.TLV_RAM_INFO_TAG, bytes(packet))

	@classmethod
	def pack_temp_sensors(cls, data: list) -> bytes:
		packet = bytearray()
		for item in data:
			packet.extend(cls.pack_str_easy(item['name']))
			packet.extend(struct.pack(">B", len(item['values'])))

			for tem_vals in item['values']:
				packet.extend(struct.pack(">I", tem_vals['input']))
				packet.extend(struct.pack(">I", tem_vals['max']))
				packet.extend(cls.pack_str_easy(tem_vals['label']))

		return cls.pack_tlv(cls.TLV_TEMP_INFO_TAG, bytes(packet))

	@classmethod
	def pack_block_devices(cls, data: list) -> bytes | None:
		if not data:
			return None

		packet = bytearray()

		'''
			0. Is rotation deivce
			1. Is hotplug device
			2. Reserved
			3. Reserved
			4. Reserved
			5. Reserved
			6. Reserved
			7. Reserved
		'''

		for item in data:
			flags = 0x00
			if item['rota']:
				flags |= (1 << 0)
			if item['hotplug']:
				flags |= (1 << 1)

			packet.extend(struct.pack(">B", flags))
			packet.extend(cls.pack_str_easy(item['dev']))
			packet.extend(cls.pack_str_easy(item['mnt']))
			packet.extend(cls.pack_str_easy(item['label']))
			packet.extend(struct.pack(">Q", item['total'])) # total
			packet.extend(struct.pack(">Q", item['used']))  # used
			packet.extend(struct.pack(">Q", item['avail']))
			packet.extend(struct.pack(">Q", item['r_rate']))
			packet.extend(struct.pack(">Q", item['w_rate']))

		return cls.pack_tlv(cls.TLV_DISKS_INFO_TAG, bytes(packet))

	@classmethod
	def pack_net_devices(cls, data: list) -> bytes | None:
		if not data:
			return None

		packet = bytearray()

		for item in data:
			packet.extend(struct.pack(">B", item['state']))
			packet.extend(struct.pack(">B", item['type']))
			packet.extend(cls.pack_str_easy(item['ifname']))
			packet.extend(cls.mac2bin(item['mac']))
			packet.extend(cls.ip2long(item['ipv4']))
			packet.extend(struct.pack(">Q", item['rx']))
			packet.extend(struct.pack(">Q", item['tx']))
			packet.extend(struct.pack(">Q", item['rx_speed']))
			packet.extend(struct.pack(">Q", item['tx_speed']))
			packet.extend(cls.pack_str_easy(item['ssid']))
			packet.extend(struct.pack(">b", item['signal']))

		return cls.pack_tlv(cls.TLV_NET_INFO_TAG, bytes(packet))

	@classmethod
	def pack_time_stamp(cls, time: float) -> bytes:
		packet = bytearray()
		packet.extend(struct.pack("<q", time))

		return cls.pack_tlv(cls.TLM_TIME_SYNC, bytes(packet))