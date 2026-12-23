#include "ov004_wifi.h"

extern void func_ov004_021f6318(void);

void func_ov004_021f3598(void)
{
    if (func_ov004_021fed24(1)) {
        return;
    }
    if (func_ov004_021fed24(0)) {
        return;
    }
    func_ov004_021feff8(0);
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e7944(0, 0);
    func_ov004_021e7908(0, 1);
    func_ov004_021e7958(func_ov004_021f6318);
}
