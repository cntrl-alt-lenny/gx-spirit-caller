#ifndef OV004_AES_H
#define OV004_AES_H

/* AES for the WARPSTAR client's key wrap, one block at a time: the public Rijndael
 * reference code (rijndael-alg-fst.c), with its names. */

#include "ov004_sdk.h"

#define Te0 gOv004_AesTe0
#define Te1 gOv004_AesTe1
#define Te2 gOv004_AesTe2
#define Te3 gOv004_AesTe3
#define Te4 gOv004_AesTe4
#define Td0 gOv004_AesTd0
#define Td1 gOv004_AesTd1
#define Td2 gOv004_AesTd2
#define Td3 gOv004_AesTd3
#define Td4 gOv004_AesTd4
#define rcon gOv004_AesRcon

#define GETU32(p) (((u32)(p)[0] << 24) ^ ((u32)(p)[1] << 16) ^ ((u32)(p)[2] << 8) ^ ((u32)(p)[3]))
#define PUTU32(p, v) \
    { \
        (p)[0] = (u8)((v) >> 24); \
        (p)[1] = (u8)((v) >> 16); \
        (p)[2] = (u8)((v) >> 8); \
        (p)[3] = (u8)(v); \
    }

extern const u32 Te0[256];
extern const u32 Te1[256];
extern const u32 Te2[256];
extern const u32 Te3[256];
extern const u32 Te4[256];
extern const u32 Td0[256];
extern const u32 Td1[256];
extern const u32 Td2[256];
extern const u32 Td3[256];
extern const u32 Td4[256];
extern const u32 rcon[10];

extern void Ov004_AesDecrypt(const u32 *roundKeys, int rounds, const u8 *in,
                                u8 *out);      /* decrypts */
extern void Ov004_AesEncrypt(const u32 *roundKeys, int rounds, const u8 *in,
                                u8 *out);      /* encrypts */
extern int Ov004_AesSetDecryptKey(u32 *roundKeys, const u8 *key,
                               int bits);                        /* to decrypt */
extern int Ov004_AesSetEncryptKey(u32 *roundKeys, const u8 *key,
                               int bits);                        /* to encrypt */

#endif
