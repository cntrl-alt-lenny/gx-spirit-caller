#pragma thumb on
#include "ov004_aoss.h"
/* Adds the pad to the second half of the data. */
void func_ov004_021dbd94(const s8 *pad, u8 *data, int size) {
    int half = size / 2;
    int i;
    for (i = 0; i < half; i++)
        data[half + i] ^= pad[i];
}
