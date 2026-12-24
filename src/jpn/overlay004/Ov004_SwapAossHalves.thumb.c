#pragma thumb on
#include "ov004_aoss.h"

/* Swaps the halves of the data. */
void Ov004_SwapAossHalves(u8 *data, int size, u8 *buffer) {
    int half = size / 2;

    Ov004_AossMemcpy(buffer, data + half, half);
    Ov004_AossMemcpy(buffer + half, data, half);
    Ov004_AossMemcpy(data, buffer, size);
}
