#include "ov004_wifi.h"

extern unsigned char data_ov004_0229391c;

void func_ov004_021ea2b4(void) {
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (func_ov004_021e80e4() == 0) {
        return;
    }
    func_ov004_021e3e1c();
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    func_ov004_021ff5d4(0, 0x15);
    func_ov004_021e7730(0, 1);
    if (data_ov004_0229391c == 0) {
        func_ov004_021e7744(func_ov004_021eb438);
    } else if (data_ov004_0229391c == 2) {
        func_ov004_021e7744(func_ov004_021eb03c);
    } else {
        func_ov004_021e7744(func_ov004_021ea76c);
    }
}
