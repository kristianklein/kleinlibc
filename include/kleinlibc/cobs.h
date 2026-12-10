#ifndef KLEINLIBC_COBS_H
#define KLEINLIBC_COBS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define COBS_MAX_OUTPUT_LENGTH(input_length) ((size_t)input_length + (((size_t)input_length + 253U) / 254U) + 1) // Always round up. Include frame delimiter.

size_t cobs_encode(uint8_t* output, size_t output_length, const uint8_t* input, size_t input_length);
size_t cobs_decode(uint8_t* output, size_t output_length, const uint8_t* input, size_t input_length);

#endif