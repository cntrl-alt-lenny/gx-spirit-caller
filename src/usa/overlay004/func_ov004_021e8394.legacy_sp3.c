#include "ov004_wifi.h"

extern int func_ov004_021df02c(int priority, int count, void (*report)(WarpStatus *status), void *(*alloc)(int size),
                               void (*release)(void *p), int stackSize);

void func_ov004_021e8394(void)
{
    data_ov004_022938f8 = func_ov004_021ff71c(0xc, -4);
    if (func_ov004_021df02c(0xf, 0x40, func_ov004_021e8268, func_ov004_021e8258, func_ov004_021e824c, 0x800) != 1)
        func_02093b08();
    func_02091680(0xa);
}
