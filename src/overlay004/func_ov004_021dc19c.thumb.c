#pragma thumb on
#include "ov004_aoss.h"
/* Encrypts or decrypts some data. */
void func_ov004_021dc19c(AossCipher *cipher, u8 *out, const u8 *data, u32 size) {
    u32 i;
    for (i = 0; i < size; i++) {
        u8 pad = func_ov004_021dc154(cipher);
        out[i] = pad ^ data[i];
    }
}
