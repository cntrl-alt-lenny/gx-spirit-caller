#include "ov004_wifi.h"

extern char *func_020aadcc(char *dst, const char *src, unsigned int n);
extern unsigned char data_ov004_02208d48[];
extern char data_ov004_02293870[];

char *func_ov004_021e3944(const char *src)
{
    int idx;

    func_020aadcc(data_ov004_02293870, src, 0x3f);
    if (((const u8 *)src)[5] == 'x') {
        return data_ov004_02293870;
    }
    idx = func_ov004_021e76bc();
    if (((const u8 *)src)[5] == 'y' && idx != 0) {
        return data_ov004_02293870;
    }
    data_ov004_02293870[5] = data_ov004_02208d48[idx];
    return data_ov004_02293870;
}
