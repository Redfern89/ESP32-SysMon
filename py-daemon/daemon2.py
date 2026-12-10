#!/usr/bin/env python3
"""Backward-compatible entry point; prefer ``python -m sysmon_daemon``."""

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
