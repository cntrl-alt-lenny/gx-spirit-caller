#ifndef GAME_DIGEST_TABLES_H_
#define GAME_DIGEST_TABLES_H_

#include "digest_callbacks.h"

extern unsigned char gCpsMd5WordOrder[4][16];
extern DigestTemplate gDgtHash2HmacTemplate[1];

extern int MATH_CalcCRC8(unsigned char *table, const void *data, int size);
extern void MATHi_CRC8InitTable(unsigned char *table, int poly);
extern void MATHi_CRC8Update(unsigned char *table, unsigned char *state_ptr,
    const unsigned char *data, unsigned int len);
extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);
extern void MATHi_CRC16UpdateRev(unsigned short *table, unsigned short *state_ptr,
    unsigned char *data, unsigned int len);
extern void MATHi_CRC32UpdateRev(unsigned int *table, unsigned int *crcPtr, const void *buffer,
    unsigned int len);

#endif
