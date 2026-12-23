#include <nitro/math_crc.h>

int DWC_CheckUserData(char *p) {
    unsigned int table[256];
    int crc;

    MATHi_CRC32InitTableRev(table, 0xedb88320);
    crc = MATH_CalcCRC32((int)table, (int)p, 0x3c);
    return crc == *(int *)(p + 0x3c);
}
