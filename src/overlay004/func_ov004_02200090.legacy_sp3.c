#include "ov004_wifi.h"

extern int func_0209a3f8(unsigned short *out);
extern void func_0209a2b0(short *p);
extern void func_0209a0a4(u32 a, u32 b, void *entries, u32 n);
extern void func_02099c38(int mask);
extern u32 func_02099c24(u32 arg);

void func_ov004_02200090(void)
{
    unsigned short buf[6];

    data_ov004_02293c94 = func_ov004_021ff97c(0x3a, 4);
    if (func_0209a3f8(buf) == 0)
        func_02093bfc();
    func_0209a2b0((short *)buf);
    func_0209a0a4(0, 4, data_ov004_02293c94, 5);
    func_02099c38(2);
    if (func_02099c24(2) != 0)
        func_02093bfc();
    func_ov004_02200044();
}
