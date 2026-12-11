#ifndef KLEINLIBC_CHECKSUM_H
#define KLEINLIBC_CHECKSUM_H

#include <stdint.h>
#include <stddef.h>

uint8_t checksum_xor(uint8_t* buffer, size_t length);

uint16_t checksum_crc16_ccitt_false(uint8_t* data, size_t length);

#endif