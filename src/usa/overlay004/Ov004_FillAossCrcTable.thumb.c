#pragma thumb on
#include "ov004_aoss.h"

/* Fills the table of the reflected CRC-32. */
void Ov004_FillAossCrcTable(int unused, u32 *table) {
    u32 crc;
    int i;
    int bit;

    for (i = 0; i < 256; i++) {
        crc = i;
        for (bit = 0; bit < 8; bit++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xedb88320;
            } else {
                crc >>= 1;
            }
        }
        *table++ = crc;
    }
}
