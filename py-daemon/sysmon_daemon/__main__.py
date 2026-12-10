"""Run the daemon with ``python -m sysmon_daemon`` from this directory."""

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
