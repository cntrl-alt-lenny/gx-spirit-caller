#pragma thumb on
#include "ov004_aoss.h"
/* Scrambles or unscrambles some data in place. */
int func_ov004_021dc020(void *data, int size, const char *key, int keyLength) {
    s8 *pad;
    u8 *buffer;
    int round;
    pad = func_ov004_021de250(size / 2);
    if (pad == 0) return -1;
    buffer = func_ov004_021de250(size);
    if (buffer == 0) {
        func_ov004_021de23c(pad);
        return -1;
    }
    for (round = 0; round < 2; round++) {
        func_ov004_021dbfd4(round, pad, size, (const s8 *)key, keyLength);
        func_ov004_021dbfa8(pad, data, size);
        func_ov004_021dbf6c(data, size, buffer);
    }
    func_ov004_021de23c(pad);
    func_ov004_021de23c(buffer);
    return 0;
}
