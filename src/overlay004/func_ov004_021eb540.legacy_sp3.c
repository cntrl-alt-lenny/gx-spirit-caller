#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b88;

void func_ov004_021eb540(void) {
    func_ov004_021fec44(2, 0, 0x15, 8);
    func_ov004_021ff890(0, 0x15);
    if (data_ov004_02293b88 != 0) {
        func_ov004_021fec44(2, 1, 1, 8);
        func_ov004_021ff890(1, 1);
    }
    func_ov004_021e7958(func_ov004_021eb4f4);
}
