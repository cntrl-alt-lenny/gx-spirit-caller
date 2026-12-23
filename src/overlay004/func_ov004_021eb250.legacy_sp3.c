#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b84;

void func_ov004_021eb250(void) {
    data_ov004_02293b84 = 0;
    func_ov004_021eb1cc();
    func_ov004_021e3a0c(0x21);
    func_ov004_021e7958(func_ov004_021eb190);
}
