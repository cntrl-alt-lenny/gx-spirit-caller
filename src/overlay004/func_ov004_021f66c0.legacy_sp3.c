#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c14;
extern void func_ov004_021f65e8(void);

void func_ov004_021f66c0(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    func_ov004_021e36c4();
    if (data_ov004_02293c14 == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021f65e8);
}
