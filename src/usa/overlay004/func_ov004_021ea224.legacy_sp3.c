#include "ov004_wifi.h"

extern unsigned char data_ov004_0229391c;

void func_ov004_021ea224(int mode)
{
    if (mode == 2) {
        func_ov004_021f7f44();
        data_ov004_0229391c = 1;
        func_ov004_021f8924();
        func_ov004_021f8988(0x10);
    } else if (mode == 3) {
        data_ov004_0229391c = 2;
        func_ov004_021f8924();
        func_ov004_021f8988(0x12);
    } else {
        data_ov004_0229391c = 0;
        func_ov004_021f8924();
        func_ov004_021f8988(0x12);
    }
    func_ov004_021e80cc(0);
    func_ov004_021e813c();
    func_ov004_021e7744(func_ov004_021ea360);
}
