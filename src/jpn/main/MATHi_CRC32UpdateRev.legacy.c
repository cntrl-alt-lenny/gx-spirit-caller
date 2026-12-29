#include "../game/digest_tables.h"

void MATHi_CRC32UpdateRev(unsigned int *table, unsigned int *crcPtr, const void *buffer,
    unsigned int len) {
    const unsigned char *data = buffer;
    unsigned int crc = *crcPtr;
    unsigned int i;

    for (i = 0; i < len; i++) {
        crc = table[(crc ^ *data) & 0xff] ^ (crc >> 8);
        data++;
    }
    *crcPtr = crc;
}
