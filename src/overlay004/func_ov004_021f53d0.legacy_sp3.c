#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c00;
extern void func_ov004_021f5270(void);

void func_ov004_021f53d0(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293c00 != 0) {
        func_ov004_021e36c4();
    }
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x14, 8);
    func_ov004_021e7958(func_ov004_021f5270);
}
