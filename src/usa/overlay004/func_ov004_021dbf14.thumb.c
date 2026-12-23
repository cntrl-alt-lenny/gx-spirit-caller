#pragma thumb on
#include "ov004_aoss.h"
/* The checksum of some data: the last byte of its CRC-32. */
extern u32 data_ov004_022916d0[0x100];
int func_ov004_021dbf14(const u8 *data, int size) {
    return (u8)(func_ov004_021dbed4(0xffffffff, data, size, 0, data_ov004_022916d0) ^ 0xffffffff);
}
