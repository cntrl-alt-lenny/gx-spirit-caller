#pragma thumb on
#include "ov004_aoss.h"

/* Continues a CRC-32 over some data. The table is filled first unless it is
 * known to be ready. */
u32 Ov004_UpdateAossCrc(u32 crc, const u8 *data, int size, int ready, u32 *table) {
    int i;

    if (ready == 0) {
        Ov004_FillAossCrcTable(ready, table);
    }
    for (i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 0xff];
    }
    return crc;
}
