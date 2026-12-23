#include "ov004_wifi.h"

extern void func_ov004_021f4dd4(void);

void func_ov004_021f4e20(void) {
    func_ov004_021fec44(2, 1, 1, 8);
    func_ov004_021fec44(2, 0, 0x14, 8);
    func_ov004_021ff890(1, 1);
    func_ov004_021ff890(0, 0x14);
    func_ov004_021e7958(func_ov004_021f4dd4);
}
