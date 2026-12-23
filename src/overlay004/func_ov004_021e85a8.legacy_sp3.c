#include "ov004_wifi.h"

extern int func_ov004_021df240(int priority, int count, void (*report)(WarpStatus *status), void *(*alloc)(u32 size),
                               void (*release)(void *p), int stackSize);

void func_ov004_021e85a8(void)
{
    data_ov004_02293b58 = func_ov004_021ff97c(0xc, -4);
    if (func_ov004_021df240(0xf, 0x40, func_ov004_021e847c, func_ov004_021e846c, func_ov004_021e8460, 0x800) != 1)
        func_02093bfc();
    func_02091768(0xa);
}
