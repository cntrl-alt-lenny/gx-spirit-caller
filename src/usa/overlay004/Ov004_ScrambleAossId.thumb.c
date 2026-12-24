#pragma thumb on
#include "ov004_aoss.h"

/* Scrambles or unscrambles some data in place. */
int Ov004_ScrambleAossId(void *data, int size, const char *key, int keyLength) {
    s8 *pad;
    u8 *buffer;
    int round;

    pad = Ov004_AossMalloc(size / 2);
    if (pad == 0) {
        return -1;
    }
    buffer = Ov004_AossMalloc(size);
    if (buffer == 0) {
        Ov004_AossFree(pad);
        return -1;
    }
    for (round = 0; round < 2; round++) {
        Ov004_MakeAossPad(round, pad, size, (const s8 *)key, keyLength);
        Ov004_AddAossPad(pad, data, size);
        Ov004_SwapAossHalves(data, size, buffer);
    }
    Ov004_AossFree(pad);
    Ov004_AossFree(buffer);
    return 0;
}
