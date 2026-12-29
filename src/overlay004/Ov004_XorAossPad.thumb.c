#pragma thumb on
#include "ov004_aoss.h"

/* XOR the pad with the second half of the data. */
void Ov004_XorAossPad(const s8 *pad, u8 *data, int size) {
    int half = size / 2;
    int i;

    for (i = 0; i < half; i++) {
        data[half + i] ^= pad[i];
    }
}
