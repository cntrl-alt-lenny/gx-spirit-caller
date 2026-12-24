#pragma thumb on
#include "ov004_aoss.h"

extern u32 gOv004_AossCrcTable[0x100];

/* The checksum of some data: the last byte of its CRC-32. */
int Ov004_GetAossChecksum(const u8 *data, int size) {
    return (u8)(Ov004_UpdateAossCrc(0xffffffff, data, size, 0, gOv004_AossCrcTable) ^ 0xffffffff);
}
