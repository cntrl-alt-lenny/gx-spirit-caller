#pragma thumb on
#include "ov004_aoss.h"

/* The key setup, with a state of `size` bytes. */
void Ov004_InitAossCipher(AossCipher *cipher, const u8 *key, u32 keyLength, u32 size) {
    u8 *state = cipher->state;
    u32 byte, other;
    u32 i, j, k;

    cipher->i = cipher->j = 0;
    cipher->size = size;
    for (i = 0; i < size; i++) {
        state[i] = i;
    }
    j = 0;
    k = 0;
    for (i = 0; i < size; i++) {
        byte = state[i];
        j = (byte + (j + key[k])) % cipher->size;
        other = state[j];
        state[j] = byte;
        state[i] = other;
        k++;
        if (k >= keyLength) {
            k = 0;
        }
    }
}
