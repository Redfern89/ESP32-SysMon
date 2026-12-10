"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html

Run the daemon with ``python -m sysmon_daemon`` from this directory.
"""

from .app import SysMonDaemon
from .config import BAUDRATE, SERIAL_PORT


def main() -> None:
    daemon = SysMonDaemon(SERIAL_PORT, BAUDRATE)
    try:
        daemon.run()
    except KeyboardInterrupt:
        print("\nControl-C^")
    finally:
        daemon.shutdown()


if __name__ == "__main__":
    main()
