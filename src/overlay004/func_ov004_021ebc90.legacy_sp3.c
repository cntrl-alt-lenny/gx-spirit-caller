#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b98;

void func_ov004_021ebc90(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293b98 == 0) {
        if (func_ov004_021e82f8() == 0) {
            return;
        }
    }
    func_ov004_021e36c4();
    if (data_ov004_02293b98 == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021ebb6c);
}
