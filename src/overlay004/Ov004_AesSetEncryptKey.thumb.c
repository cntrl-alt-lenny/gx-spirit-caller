#pragma thumb on
#include "ov004_aes.h"

/* AES: the round keys to encrypt with. Returns the number of rounds, 0 for an
 * unknown key size. */
int Ov004_AesSetEncryptKey(u32 *roundKeys, const u8 *key, int bits) {
    int i = 0;
    u32 temp;

    roundKeys[0] = GETU32(key);
    roundKeys[1] = GETU32(key + 4);
    roundKeys[2] = GETU32(key + 8);
    roundKeys[3] = GETU32(key + 12);
    if (bits == 128) {
        for (;;) {
            temp = roundKeys[3];
            roundKeys[4] = roundKeys[0] ^ (Te4[(temp >> 16) & 0xff] & 0xff000000) ^
                           (Te4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                           (Te4[temp & 0xff] & 0x0000ff00) ^ (Te4[temp >> 24] & 0x000000ff) ^
                           rcon[i];
            roundKeys[5] = roundKeys[1] ^ roundKeys[4];
            roundKeys[6] = roundKeys[2] ^ roundKeys[5];
            roundKeys[7] = roundKeys[3] ^ roundKeys[6];
            if (++i == 10) {
                return 10;
            }
            roundKeys += 4;
        }
    }
    roundKeys[4] = GETU32(key + 16);
    roundKeys[5] = GETU32(key + 20);
    if (bits == 192) {
        for (;;) {
            temp = roundKeys[5];
            roundKeys[6] = roundKeys[0] ^ (Te4[(temp >> 16) & 0xff] & 0xff000000) ^
                           (Te4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                           (Te4[temp & 0xff] & 0x0000ff00) ^ (Te4[temp >> 24] & 0x000000ff) ^
                           rcon[i];
            roundKeys[7] = roundKeys[1] ^ roundKeys[6];
            roundKeys[8] = roundKeys[2] ^ roundKeys[7];
            roundKeys[9] = roundKeys[3] ^ roundKeys[8];
            if (++i == 8) {
                return 12;
            }
            roundKeys[10] = roundKeys[4] ^ roundKeys[9];
            roundKeys[11] = roundKeys[5] ^ roundKeys[10];
            roundKeys += 6;
        }
    }
    roundKeys[6] = GETU32(key + 24);
    roundKeys[7] = GETU32(key + 28);
    if (bits == 256) {
        for (;;) {
            temp = roundKeys[7];
            roundKeys[8] = roundKeys[0] ^ (Te4[(temp >> 16) & 0xff] & 0xff000000) ^
                           (Te4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                           (Te4[temp & 0xff] & 0x0000ff00) ^ (Te4[temp >> 24] & 0x000000ff) ^
                           rcon[i];
            roundKeys[9] = roundKeys[1] ^ roundKeys[8];
            roundKeys[10] = roundKeys[2] ^ roundKeys[9];
            roundKeys[11] = roundKeys[3] ^ roundKeys[10];
            if (++i == 7) {
                return 14;
            }
            temp = roundKeys[11];
            roundKeys[12] = roundKeys[4] ^ (Te4[temp >> 24] & 0xff000000) ^
                            (Te4[(temp >> 16) & 0xff] & 0x00ff0000) ^
                            (Te4[(temp >> 8) & 0xff] & 0x0000ff00) ^
                            (Te4[temp & 0xff] & 0x000000ff);
            roundKeys[13] = roundKeys[5] ^ roundKeys[12];
            roundKeys[14] = roundKeys[6] ^ roundKeys[13];
            roundKeys[15] = roundKeys[7] ^ roundKeys[14];
            roundKeys += 8;
        }
    }
    return 0;
}
