import struct

class Packer:
	@classmethod
	def _pack_int_list(cls, tag: int, value: list[int], fmt_char: str) -> bytes | None:
		if not value:
			return None

		values = [int(b) for b in value]
		payload = struct.pack(f">{len(values)}{fmt_char}", *values)
		return struct.pack(">BH", tag, len(payload)) + payload

	@classmethod
	def pack_str(cls, tag: int, value: str) -> bytes:
		enc_value = value.encode('utf-8', errors='ignore')
		return struct.pack(f">BH{len(enc_value)}s", tag, len(enc_value), enc_value)

	@classmethod
	def pack_str_easy(cls, value: str) -> bytes:
		enc_value = value.encode('utf-8', errors='ignore')
		return struct.pack(f">H{len(enc_value)}s", len(enc_value), enc_value)

	@classmethod
	def pack_u8(cls, tag: int, value: int):
		return struct.pack(">BHB", tag, 1, value)

	@classmethod
	def pack_u16(cls, tag: int, value: int):
		return struct.pack(">BHH", tag, 2, value)

	@classmethod
	def pack_u32(cls, tag: int, value: int):
		return struct.pack(">BHI", tag, 4, value)

	@classmethod
	def pack_u64(cls, tag: int, value: int):
		return struct.pack(">BHQ", tag, 8, value)

	@classmethod
	def pack_u8_list(cls, tag: int, value: list[int]) -> bytes | None:
		return cls._pack_int_list(tag, value, "B")

	@classmethod
	def pack_u16_list(cls, tag: int, value: list[int]) -> bytes | None:
		return cls._pack_int_list(tag, value, "H")

	@classmethod
	def pack_u32_list(cls, tag: int, value: list[int]) -> bytes | None:
		return cls._pack_int_list(tag, value, "I")

	@classmethod
	def pack_u64_list(cls, tag: int, value: list[int]) -> bytes | None:
		return cls._pack_int_list(tag, value, "Q")

	@classmethod
	def net2bin(cls, value: str) -> bytes:
		clean_data = value.replace(":", "").replace("-", "").replace(".", "")
		return bytes.fromhex(clean_data)

	@classmethod
	def mac2bin(cls, mac: str) -> bytes:
		parts = mac.strip().replace('-', ':').split(':')
		
		if len(parts) != 6 or any(len(p) != 2 for p in parts):
			return b"\x00\x00\x00\x00\x00\x00"

		try:
			return bytes.fromhex(''.join(parts))
		except ValueError:
			return b"\x00\x00\x00\x00\x00\x00"

	@classmethod
	def ip2long(cls, ip: str) -> bytes:
		parts = ip.strip().split('.')
		
		if len(parts) != 4:
			return b"\x00\x00\x00\x00"
		try:
			octets = [int(p) for p in parts]
			
			# Проверяем, что каждое число от 0 до 255
			if any(o < 0 or o > 255 for o in octets):
				return b"\x00\x00\x00\x00"

			return bytes(octets)
		except ValueError:
			return b"\x00\x00\x00\x00"

	@classmethod
	def pack_computer_info(cls, whoami: str, hostname: str, os_name: str) -> bytes:
		packet = bytearray()
		packet.extend(cls.pack_str_easy(whoami))
		packet.extend(cls.pack_str_easy(hostname))
		packet.extend(cls.pack_str_easy(os_name))

		payload = bytes(packet)
		return struct.pack(">BH", 0x01, len(payload)) + payload

	@classmethod
	def pack_processor_info(cls, cpu_name: str, usage: int, cores_usage: list, clocks: list) -> bytes:
		packet = bytearray()
		packet.extend(cls.pack_str_easy(cpu_name))
		packet.extend(struct.pack(">B", usage))
		packet.extend(struct.pack(">B", len(cores_usage)))
		packet.extend(struct.pack(f">{len(cores_usage)}B", *cores_usage))
		packet.extend(struct.pack(f">{len(clocks)}H", *clocks))

		payload = bytes(packet)
		return struct.pack(">BH", 0x02, len(payload)) + payload

	@classmethod
	def pack_ram_stats(cls, data: dict) -> bytes:
		packet = bytearray()
		packet.extend(struct.pack(">Q", data['total']))
		packet.extend(struct.pack(">Q", data['free']))
		packet.extend(struct.pack(">Q", data['avail']))

		payload = bytes(packet)
		return struct.pack(">BH", 0x03, len(payload)) + payload

	@classmethod
	def pack_ram_info(cls, data: list) -> bytes:
		packet = bytearray()
		packet.extend(struct.pack(">B", len(data)))

		for item in data:
			packet.extend(cls.pack_str_easy(item['size']))
			packet.extend(cls.pack_str_easy(item['manufacturer']))
			packet.extend(cls.pack_str_easy(item['part_number']))
			packet.extend(cls.pack_str_easy(item['speed']))
			packet.extend(cls.pack_str_easy(item['type']))

		paylaod = bytes(packet)
		return struct.pack(">BH", 0x07, len(paylaod)) + paylaod

	@classmethod
	def pack_temp_sensors(cls, data: list) -> bytes:
		packet = bytearray()
		for item in data:
			packet.extend(cls.pack_str_easy(item['sensor_name']))
			packet.extend(struct.pack(">H", item['temp']))

		payload = bytes(packet)
		return struct.pack(">BH", 0x04, len(payload)) + payload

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
			packet.extend(struct.pack(">Q", item['total']))
			packet.extend(struct.pack(">Q", item['used']))
			packet.extend(struct.pack(">Q", item['avail']))

		payload = bytes(packet)
		return struct.pack(">BH", 0x05, len(payload)) + payload

	@classmethod
	def pack_net_devices(cls, data: list) -> bytes | None:
		if not data:
			return None

		packet = bytearray()

		for item in data:
			packet.extend(struct.pack(">B", item['type']))
			packet.extend(cls.pack_str_easy(item['ifname']))
			packet.extend(cls.mac2bin(item['mac']))
			packet.extend(cls.ip2long(item['ipv4']))
			packet.extend(struct.pack(">Q", item['rx']))
			packet.extend(struct.pack(">Q", item['tx']))
			packet.extend(cls.pack_str_easy(item['ssid']))
			packet.extend(struct.pack(">B", item['signal']))

		payload = bytes(packet)
		return struct.pack(">BH", 0x06, len(payload)) + payload