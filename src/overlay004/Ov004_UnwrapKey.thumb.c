#pragma thumb on
#include "ov004_aes.h"
#include "ov004_warp.h"

/* RFC 3394 key unwrap: the data is 8 bytes shorter than `in`. Returns 1 when the
 * check value is right. (It copies size - 1 bytes, 7 too many.) */
int Ov004_UnwrapKey(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize) {
    u64 t;
    u32 check[2];
    u8 block[2][8];
    u32 roundKeys[80];
    int i, j, count, rounds;
    int result = 1;

    check[0] = 0xa6a6a6a6;
    check[1] = 0xa6a6a6a6;
    if ((size & 7) != 0 || (keySize & 7) != 0) {
        return 0;
    }
    count = (size - 1) >> 3;
    if (count < 2) {
        return 0;
    }
    rounds = Ov004_AesSetDecryptKey(roundKeys, key, keySize * 8);
    __memcpy(block[0], in, 8);
    memcpy(out, in + 8, size - 1);
    for (j = 5; j >= 0; j--) {
        for (i = count; i > 0; i--) {
            t = Swap64((u64)count * j + i);
            Ov004_XorKeyWrapBlocks(block[0], (u8 *)&t, block[0]);
            __memcpy(block[1], out + (i - 1) * 8, 8);
            Ov004_AesDecrypt(roundKeys, rounds, block[0], block[0]);
            __memcpy(out + (i - 1) * 8, block[1], 8);
        }
    }
    if (memcmp(check, block, 8) != 0) {
        result = 0;
    }
    return result;
}
