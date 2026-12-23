#ifndef OV004_AES_H
#define OV004_AES_H

/* AES for the WARPSTAR client's key wrap, one block at a time: the public Rijndael
 * reference code (rijndael-alg-fst.c), with its names. */

#include "ov004_sdk.h"

#define Te0 data_ov004_02207100
#define Te1 data_ov004_02207500
#define Te2 data_ov004_02207900
#define Te3 data_ov004_02207d00
#define Te4 data_ov004_02208100
#define Td0 data_ov004_02208500
#define Td1 data_ov004_02208900
#define Td2 data_ov004_02206500
#define Td3 data_ov004_02206900
#define Td4 data_ov004_02206d00
#define rcon data_ov004_022064d8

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

extern void func_ov004_021dfc60(const u32 *roundKeys, int rounds, const u8 *in, u8 *out);      /* decrypts */
extern void func_ov004_021e0088(const u32 *roundKeys, int rounds, const u8 *in, u8 *out);      /* encrypts */
extern int func_ov004_021e04a8(u32 *roundKeys, const u8 *key, int bits);                        /* to decrypt */
extern int func_ov004_021e066c(u32 *roundKeys, const u8 *key, int bits);                        /* to encrypt */

#endif
