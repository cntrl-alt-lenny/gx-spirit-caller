#pragma thumb on
#include "ov004_aoss.h"

/* Reads a little-endian number of `size` bytes. */
u32 Ov004_ReadAossNumber(const u8 *p, int size) {
    u32 value = 0;
    int i;
    const u8 *last = p + (size - 1);

    for (i = 0; i < size; i++) {
        value = (value << 8) + *last--;
    }
    return value;
}
