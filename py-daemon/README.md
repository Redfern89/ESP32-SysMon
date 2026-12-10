# Python daemon layout

The daemon runtime is organized as a small package:

- `sysmon_daemon/app.py` coordinates sampling, command handling, and shutdown.
- `sysmon_daemon/serial_transport.py` owns synchronized serial-port I/O.
- `sysmon_daemon/serial_protocol.py` incrementally decodes incoming TLV frames.
- `sysmon_daemon/config.py` contains serial and framing settings.
- `control.py`, `proto.py`, and `sysinfo.py` remain focused domain modules for audio control, packet encoding, and host data collection.

Run from this directory with `python -m sysmon_daemon`. The old `python daemon2.py` entry point and `SysMon_Daemon` class name remain available for existing deployments.
