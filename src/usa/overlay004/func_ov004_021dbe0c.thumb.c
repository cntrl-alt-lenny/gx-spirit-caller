#pragma thumb on
#include "ov004_aoss.h"
/* Scrambles or unscrambles some data in place. */
int func_ov004_021dbe0c(void *data, int size, const char *key, int keyLength) {
    s8 *pad;
    u8 *buffer;
    int round;
    pad = func_ov004_021de03c(size / 2);
    if (pad == 0) return -1;
    buffer = func_ov004_021de03c(size);
    if (buffer == 0) {
        func_ov004_021de028(pad);
        return -1;
    }
    for (round = 0; round < 2; round++) {
        func_ov004_021dbdc0(round, pad, size, (const s8 *)key, keyLength);
        func_ov004_021dbd94(pad, data, size);
        func_ov004_021dbd58(data, size, buffer);
    }
    func_ov004_021de028(pad);
    func_ov004_021de028(buffer);
    return 0;
}
