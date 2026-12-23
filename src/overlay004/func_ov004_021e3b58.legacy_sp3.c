#include "ov004_wifi.h"

extern char *func_020aaec0(char *dst, const char *src, unsigned int n);
extern unsigned char data_ov004_02208fa8[];
extern char data_ov004_02293ad0[];

char *func_ov004_021e3b58(const char *src)
{
    int idx;

    func_020aaec0(data_ov004_02293ad0, src, 0x3f);
    if (((const u8 *)src)[5] == 'x') {
        return data_ov004_02293ad0;
    }
    idx = func_ov004_021e78d0();
    if (((const u8 *)src)[5] == 'y' && idx != 0) {
        return data_ov004_02293ad0;
    }
    data_ov004_02293ad0[5] = data_ov004_02208fa8[idx];
    return data_ov004_02293ad0;
}
