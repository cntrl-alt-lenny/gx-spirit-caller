#pragma thumb on
#include "ov004_aoss.h"
/* Puts the contents into a message, encrypted behind a header of 4 bytes or as
 * they are. */
void func_ov004_021dc204(int encrypt, void *out, const void *data, s16 *size, s16 *flags, s8 *checksum) {
    if (encrypt == 1) {
        u16 *cipher = out;
        *flags = 1;
        func_ov004_021dc0b8(data, (u8 *)&cipher[2], *size, checksum, &cipher[1], &data_ov004_022913bc, 8);
        cipher[0] = func_ov004_021dbb58(*size);
        *size += 4;
    } else {
        func_ov004_021dbc54(out, data, *size);
    }
}
