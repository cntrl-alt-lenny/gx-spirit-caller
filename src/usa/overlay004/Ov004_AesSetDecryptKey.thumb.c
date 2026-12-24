#pragma thumb on
#include "ov004_aes.h"

/* AES: the round keys to decrypt with. Returns the number of rounds. */
int Ov004_AesSetDecryptKey(u32 *roundKeys, const u8 *key, int bits) {
    int rounds, i, j;
    u32 temp;

    rounds = Ov004_AesSetEncryptKey(roundKeys, key, bits);
    for (i = 0, j = 4 * rounds; i < j; i += 4, j -= 4) {
        temp = roundKeys[i]; roundKeys[i] = roundKeys[j]; roundKeys[j] = temp;
        temp = roundKeys[i + 1]; roundKeys[i + 1] = roundKeys[j + 1]; roundKeys[j + 1] = temp;
        temp = roundKeys[i + 2]; roundKeys[i + 2] = roundKeys[j + 2]; roundKeys[j + 2] = temp;
        temp = roundKeys[i + 3]; roundKeys[i + 3] = roundKeys[j + 3]; roundKeys[j + 3] = temp;
    }
    for (i = 1; i < rounds; i++) {
        roundKeys += 4;
        roundKeys[0] = Td0[Te4[roundKeys[0] >> 24] & 0xff] ^
                       Td1[Te4[(roundKeys[0] >> 16) & 0xff] & 0xff] ^
                       Td2[Te4[(roundKeys[0] >> 8) & 0xff] & 0xff] ^
                       Td3[Te4[roundKeys[0] & 0xff] & 0xff];
        roundKeys[1] = Td0[Te4[roundKeys[1] >> 24] & 0xff] ^
                       Td1[Te4[(roundKeys[1] >> 16) & 0xff] & 0xff] ^
                       Td2[Te4[(roundKeys[1] >> 8) & 0xff] & 0xff] ^
                       Td3[Te4[roundKeys[1] & 0xff] & 0xff];
        roundKeys[2] = Td0[Te4[roundKeys[2] >> 24] & 0xff] ^
                       Td1[Te4[(roundKeys[2] >> 16) & 0xff] & 0xff] ^
                       Td2[Te4[(roundKeys[2] >> 8) & 0xff] & 0xff] ^
                       Td3[Te4[roundKeys[2] & 0xff] & 0xff];
        roundKeys[3] = Td0[Te4[roundKeys[3] >> 24] & 0xff] ^
                       Td1[Te4[(roundKeys[3] >> 16) & 0xff] & 0xff] ^
                       Td2[Te4[(roundKeys[3] >> 8) & 0xff] & 0xff] ^
                       Td3[Te4[roundKeys[3] & 0xff] & 0xff];
    }
    return rounds;
}
