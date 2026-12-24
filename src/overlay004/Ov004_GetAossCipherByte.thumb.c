#pragma thumb on
#include "ov004_aoss.h"

/* The next byte of the cipher stream. */
int Ov004_GetAossCipherByte(AossCipher *cipher) {
    u8 *state = cipher->state;
    int i = (u8)((cipher->i + 1) % cipher->size);
    u8 a = state[i];
    int j = (u8)((a + cipher->j) % cipher->size);
    u8 b = state[j];

    cipher->i = i;
    cipher->j = j;
    state[j] = a;
    state[i] = b;
    return state[(a + b) % cipher->size];
}
