#include "ov004_wifi.h"

void func_ov004_021f7214(char *src, int x, int len, int rows)
{
    u8 *dst = data_ov004_02293c1c->map + x * 2;
    int i;

    for (i = 0; i < rows; i++) {
        func_020944a4(src, dst, len * 2);
        src += 0x40;
        dst += 0x40;
    }
}
