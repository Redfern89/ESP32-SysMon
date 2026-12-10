#!/usr/bin/env python3
"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html

Backward-compatible entry point; prefer ``python -m sysmon_daemon``.
"""

from sysmon_daemon.app import SysMonDaemon
from sysmon_daemon.config import BAUDRATE, SERIAL_PORT

# Preserve the old public class name for existing scripts/importers.
SysMon_Daemon = SysMonDaemon
PORT = SERIAL_PORT


def main() -> None:
    daemon = SysMonDaemon(PORT, BAUDRATE)
    try:
        daemon.run()
    except KeyboardInterrupt:
        print("\nControl-C^")
    finally:
        daemon.shutdown()


if __name__ == "__main__":
    main()
