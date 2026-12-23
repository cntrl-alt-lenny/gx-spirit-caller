#include "ov004_wifi.h"

void func_ov004_021f6fb4(const u16 *src, int x, int len, int rows)
{
    u8 *dst = data_ov004_022939bc->map + x * 2;
    int i;

    for (i = 0; i < rows; i++) {
        MIi_CpuCopy16(src, dst, len * 2);
        src += 0x20;
        dst += 0x40;
    }
}
