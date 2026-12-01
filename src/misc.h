#ifndef MISC_H_
#define MISC_H_

#include <stdio.h>
#include <string.h>

extern void format_bytes(uint64_t bytes, char *buf, size_t buf_size);
extern void bin2mac(const uint8_t mac[6], char *buf, size_t buf_size);
extern void long2ip(const uint8_t ipv4[4], char *buf, size_t buf_size);

#endif /* MISC_H_ */