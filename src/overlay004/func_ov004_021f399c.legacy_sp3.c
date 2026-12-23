#include "ov004_wifi.h"

extern unsigned char data_ov004_02293be4;

void func_ov004_021f399c(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293be4 == 0) {
        func_ov004_021e36c4();
    }
    if (data_ov004_02293be4 == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x14, 8);
    func_ov004_021e7958(func_ov004_021f38bc);
}
