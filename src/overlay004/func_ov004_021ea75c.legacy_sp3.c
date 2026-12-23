#include "ov004_wifi.h"

extern void func_ov004_021ea718(void);

void func_ov004_021ea75c(void)
{
    if (func_ov004_021fed24(1)) {
        return;
    }
    func_ov004_021fec44(3, 1, 0x3f, 0x40);
    func_ov004_021fec44(3, 0, 0x3f, 0x40);
    func_ov004_021e7958(func_ov004_021ea718);
}
