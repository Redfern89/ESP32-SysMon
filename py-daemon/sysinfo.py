#!/usr/bin/env python3

import subprocess
import glob
import os
import re
import json
import socket

from proto import Packer
from transliterate import translit

class SysInfo:
	_prev_cpu_stats: list[tuple[int, int]] | None = None
	usages: list = []

	@classmethod
	def _run_cmd(cls, cmd: str) -> str | None:
		env = os.environ.copy()
		env["LC_ALL"] = "C"
		result = subprocess.run(
				cmd.split(), 
				capture_output=True, 
				text=True,
				env=env
			)

		if result.returncode != 0 or not result.stdout:
			return None

		return result.stdout.strip()

	@classmethod
	def get_cpu_name(cls) -> str:
		try:
			with open("/proc/cpuinfo", "r") as f:
				for line in f:
					if "model name" in line:
						name = line.split(":")[1].strip()
						for trash in ["(R)", "(TM)", "CPU", "Processor"]:
							name = name.replace(trash, "")
						name = " ".join(name.split())
						return name
		except (OSError, ValueError):
			return None
		return None

	@classmethod
	def whoami(cls) -> str | None:
		return cls._run_cmd('whoami')

	@classmethod
	def hostname(cls) -> str | None:
		return cls._run_cmd('hostname')

	@classmethod
	def get_os_name(cls) -> str | None:
		try:
			with open('/etc/os-release', 'r') as os_f:
				for line in os_f.read().splitlines():
					if line.startswith("PRETTY_NAME="):
						return line.split('=')[1].replace('"', '')
			return None
		except (OSError, ValueError, KeyError, IndexError):
			return None

	@classmethod
	def get_kernel_version(cls) -> str | None:
		return cls._run_cmd('uname -r')
	
	@classmethod
	def uptime(cls) -> str | None:
		return cls._run_cmd('uptime -p')

	@classmethod
	def load_avg(cls) -> str | None:
		try:
			with open('/proc/loadavg', 'r') as avg_f:
				return avg_f.read().strip()
		except (OSError):
			return None

	@classmethod
	def get_default_ip(cls) -> str:
		try:
			with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
				s.connect(("8.8.8.8", 80))
				return s.getsockname()
		except OSError:
			return "127.0.0.1"


	@classmethod
	def get_ram_info(cls) -> list[dict] | None:
		result = cls._run_cmd("dmidecode -t memory")
		if not result:
			return None

		modules = []
		for block in result.split("\nHandle "):
			if "Memory Device" not in block:
				continue

			info = {}
			for line in block.splitlines():
				if ":" in line:
					key, val = line.split(":", 1)
					info[key.strip()] = val.strip()

			size = info.get("Size", "")
			if not size or "No Module Installed" in size:
				continue

			modules.append({
				"size": size,
				"manufacturer": info.get("Manufacturer", "Unknown"),
				"part_number": info.get("Part Number", "Unknown"),
				"speed": info.get("Configured Memory Speed")
				or info.get("Speed", "Unknown"),
				"type": info.get("Type", "Unknown"),
			})

		return modules

	@classmethod
	def get_cpu_cores_stats_current(cls) -> list[tuple[int, int]] | None:
		try:
			stats = []
			with open('/proc/stat', 'r') as proc_f:
				for line in proc_f.read().splitlines():
					if re.match(r'^cpu\d+', line, re.DOTALL):
						parts = tuple(line.split())
						nums = [int(x) for x in parts[1:]]
						idle = nums[3] + nums[4]
						total = sum(nums)
						stats.append((idle, total))
			return stats
		except (OSError, ValueError):
			return None

	@classmethod
	def get_cpu_clocks(cls):
		result = []
		try:
			with open('/proc/cpuinfo', 'r') as f:
				for line in f.read().splitlines():
					if re.match(r'cpu MHz', line, re.DOTALL):
						clock = int(float(line.split(':')[1].strip()))
						result.append(clock)
			return result
		except (OSError, ValueError):
			return None

	@classmethod
	def get_cpu_cores_usage(cls):
		current_cpu_usage = cls.get_cpu_cores_stats_current()
		
		if not current_cpu_usage:
			return None
		
		if cls._prev_cpu_stats is None or len(cls._prev_cpu_stats) != len(current_cpu_usage):
			cls._prev_cpu_stats = current_cpu_usage
			return [0] * len(current_cpu_usage)

		cls.usages = []

		for (prev_idle, prev_total), (curr_idle, curr_total) in zip(cls._prev_cpu_stats, current_cpu_usage):
			diff_total = curr_total - prev_total
			diff_idle = curr_idle - prev_idle

			if diff_total <= 0:
				cls.usages.append(0)
			else:
				usage = int(round((diff_total - diff_idle) / diff_total * 100))
				cls.usages.append(max(0, min(100, usage)))
		
		cls._prev_cpu_stats = current_cpu_usage
		return cls.usages

	@classmethod
	def get_cpu_usage(cls) -> int:
		return round(sum(cls.usages) / len(cls.usages)) if cls.usages else 0

	@classmethod
	def get_mem(cls) -> dict | None:
		try:
			meminfo = {}
			with open('/proc/meminfo', 'r') as ram_f:
				for line in ram_f.read().splitlines():
					parts = line.split()
					if len(parts) >= 2:
						meminfo[parts[0].removesuffix(':')] = parts[1]

				return {
					'total': int(meminfo['MemTotal']) * 1024,
					'free': int(meminfo['MemFree']) * 1024,
					'avail': int(meminfo['MemAvailable']) * 1024
				}
		except (OSError, ValueError, KeyError):
			return None

	@classmethod
	def get_temp_sensors(cls) -> list | None:
		result = []
		try:
			for name_file in glob.glob("/sys/class/hwmon/hwmon*/name"):
				sensor_name = None
				with open(name_file, 'r') as temp_f:
					sensor_name = temp_f.read().strip().upper()

				if not sensor_name:
					continue

				temp_path = os.path.join(os.path.dirname(name_file), "temp1_input")
				if os.path.exists(temp_path):
					with open(temp_path, 'r') as tf:
						t = int(tf.read().strip());
						result.append({
							"sensor_name": sensor_name,
							"temp": t
						})
			return result
		except (OSError, ValueError, KeyError):
			return None

	@classmethod
	def get_volumes_info(cls) -> dict | None:
		result = cls._run_cmd('lsblk -J -o PATH,LABEL,ROTA,HOTPLUG')

		if not result:
			return None
		
		data = json.loads(result)
		return {
			dev["path"]: {
				"label": dev.get("label") or "",
				"rota": bool(dev.get("rota")),
				"hotplug": bool(dev.get("hotplug"))
			}
			for dev in data.get("blockdevices", [])
			if dev.get("path")
		}

	@classmethod
	def get_block_devices(cls) -> list | None:
		devices = []
		result = cls._run_cmd('df -B1')
		vol_info = cls.get_volumes_info()

		if not result or not vol_info:
			return None

		for line in result.splitlines():
			if re.match(r'^/dev/(sd|hd|mmcblk|nvme|loop)', line, re.DOTALL):
				parts = line.split(maxsplit=5)
				block_dev = parts[0]
				vol_data = vol_info.get(block_dev, {})
				label = vol_data.get('label', '')
				rota = vol_data.get('rota', False)
				hotplug = vol_data.get('hotplug', False)

				devices.append({
					"dev": block_dev.removeprefix('/dev/'),
					"total": int(parts[1]),
					"used": int(parts[2]),
					"avail": int(parts[3]),
					"mnt": parts[5],
					"usage_perc": int(parts[4].rstrip('%')),
					"label": label,
					"rota": rota,
					"hotplug": hotplug
				})

		return devices

	'''
		0 - eth
		1 - tun
		2 - tap
		3 - wifi
	'''
	@classmethod
	def get_net_dev_type(cls, ifname: str) -> int:
		result = 0
		try:
			if os.path.exists(f'/sys/class/net/{ifname}/tun_flags'):
				result = 1
				with open(f'/sys/class/net/{ifname}/tun_flags', 'r') as tun_flags_f:
					tun_flags = int(tun_flags_f.read().strip(), 16)
					if tun_flags & 0x0001:
						result = 2
			if os.path.exists(f'/sys/class/net/{ifname}/phy80211') or os.path.exists(f'/sys/class/net/{ifname}/wireless'):
				result = 3

			return result
		except (OSError, ValueError):
			return None

	@classmethod
	def get_wifi_info(cls, ifname: str) -> dict:
		result = cls._run_cmd(f'iw dev {ifname} link')

		if not result:
			return None

		ssid = None
		signal = None

		for line in result.splitlines():
			line_clean = line.strip()
			if line_clean.startswith("SSID:"):
				raw_ssid = line_clean[6:]
				ssid = raw_ssid.encode('latin-1').decode('unicode_escape').encode('latin-1').decode('utf-8')
				ssid = translit(ssid, "ru", reversed=True)
			if line_clean.startswith("signal:"):
				signal = str(line_clean[8:])
				signal = re.findall(r'^-(\d+) dBm$', signal, re.DOTALL)[0]

		if not ssid and not signal:
			return None

		return {
			'ssid': ssid,
			'signal': int(signal)
		}

	@classmethod
	def get_net_devices(cls) -> dict:
		devices = []
		result = cls._run_cmd('ip -s -j addr show')

		if not result:
			return devices

		for dev in json.loads(result):
			ifname = dev.get('ifname')
			flags = dev.get('flags')
			if not ifname or not flags or ifname == "lo":
				continue

			state = 'UP' in flags
			mac = dev.get('address') or '00:00:00:00:00:00'
			addr_info = dev.get('addr_info') or []

			ipv4 = None
			for addr in addr_info:
				if addr.get('family') == 'inet':
					ipv4 = addr.get('local')
					break

			if not ipv4:
				continue

			stats64 = dev.get('stats64') or {}
			rx_bytes = stats64.get('rx', {}).get('bytes', 0)
			tx_bytes = stats64.get('tx', {}).get('bytes', 0)

			dev_type = cls.get_net_dev_type(ifname) or 0
			#wifi_info = self.get_wifi_info(ifname) if dev_type == "wifi" else None

			ssid = ""
			signal = 0

			if dev_type == 3:
				wifi_info = cls.get_wifi_info(ifname)
				if wifi_info:
					ssid = wifi_info['ssid']
					signal = wifi_info['signal']

			devices.append({
				"ifname": ifname,
				"mac": mac,
				"state": state,
				"type": dev_type,
				"ipv4": ipv4,
				"tx": tx_bytes,
				"rx": rx_bytes,
				"ssid": ssid,
				"signal": signal
			})
		return devices