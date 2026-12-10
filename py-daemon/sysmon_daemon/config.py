"""Runtime configuration for the serial daemon."""

SERIAL_PORT = "/dev/ttyACM0"
BAUDRATE = 115200

TLV_SYNC1 = 0x55
TLV_SYNC2 = 0xAA
MAX_PAYLOAD_SIZE = 1024
SLOW_PACKET_INTERVAL = 60.0
