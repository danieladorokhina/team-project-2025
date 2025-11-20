#ifndef XOR_CIPHER_H
#define XOR_CIPHER_H

#include <stddef.h>
#include <stdint.h>

void xor_buffer(uint8_t *buffer, size_t length, const char *key);

#endif