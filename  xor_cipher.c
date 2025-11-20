#include "xor_cipher.h"

void xor_buffer(uint8_t *buffer, size_t length, const char *key)
{
    if (!key || !key[0]) {
        return; 
    }

    size_t key_len = 0;
    while (key[key_len] != '\0') {
        key_len++;
    }

    for (size_t i = 0; i < length; i++) {
        buffer[i] ^= (uint8_t)key[i % key_len];
    }
}