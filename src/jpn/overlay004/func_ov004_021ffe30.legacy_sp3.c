#include "ov004_wifi.h"

extern int func_0209a304(unsigned short *out);
extern void func_0209a1bc(short *p);
extern void func_02099fb0(u32 a, u32 b, void *entries, u32 n);
extern void func_02099b44(int mask);
extern u32 func_02099b30(u32 arg);

void func_ov004_021ffe30(void)
{
    unsigned short buf[6];

    data_ov004_02293a34 = func_ov004_021ff71c(0x3a, 4);
    if (func_0209a304(buf) == 0)
        func_02093b08();
    func_0209a1bc((short *)buf);
    func_02099fb0(0, 4, data_ov004_02293a34, 5);
    func_02099b44(2);
    if (func_02099b30(2) != 0)
        func_02093b08();
    func_ov004_021ffde4();
}
