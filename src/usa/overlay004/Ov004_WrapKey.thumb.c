#pragma thumb on
#include "ov004_aes.h"
#include "ov004_warp.h"

/* RFC 3394 key wrap: `out` is 8 bytes longer than `in`. Returns 0 for a bad size. */
int Ov004_WrapKey(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize) {
    u64 t;
    u32 check[2];
    u8 block[2][8];
    u32 roundKeys[80];
    int i, j, count, rounds;

    check[0] = 0xa6a6a6a6;
    check[1] = 0xa6a6a6a6;
    if ((size & 7) != 0 || (keySize & 7) != 0) {
        return 0;
    }
    count = size >> 3;
    if (count < 2) {
        return 0;
    }
    rounds = Ov004_AesSetEncryptKey(roundKeys, key, keySize * 8);
    memcpy(out + 8, in, size);
    __memcpy(block[0], check, 8);
    for (j = 0; j < 6; j++) {
        for (i = 1; i <= count; i++) {
            __memcpy(block[1], out + i * sizeof(block[0]), 8);
            Ov004_AesEncrypt(roundKeys, rounds, block[0], block[0]);
            t = Swap64((u64)count * j + i);
            Ov004_XorKeyWrapBlocks(block[0], (u8 *)&t, block[0]);
            __memcpy(out + i * sizeof(block[0]), block[1], 8);
        }
    }
    __memcpy(out, block[0], 8);
    return 1;
}
