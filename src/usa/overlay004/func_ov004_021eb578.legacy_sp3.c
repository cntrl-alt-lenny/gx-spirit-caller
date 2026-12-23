#include "ov004_wifi.h"

extern unsigned char data_ov004_02293930;
extern unsigned char data_ov004_02293934;

void func_ov004_021eb578(void)
{
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (data_ov004_02293930 == 0 && data_ov004_02293934 == 1) {
        func_ov004_021e80c0();
    } else {
        func_ov004_021e813c();
    }
    func_ov004_021e7744(func_ov004_021eb490);
}
