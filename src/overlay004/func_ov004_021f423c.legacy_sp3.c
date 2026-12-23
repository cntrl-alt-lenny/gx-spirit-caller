#include "ov004_wifi.h"

extern unsigned short data_ov004_02293bec;
extern unsigned char data_ov004_02293be8;

void func_ov004_021f423c(void) {
    data_ov004_02293bec = 0;
    data_ov004_02293be8 = 0;
    func_ov004_021f4178();
    func_ov004_021e3834(0x33, -1, 0);
    func_ov004_021e3e48();
    func_ov004_021e3ac0(2);
    func_ov004_021e3a0c(0x33);
    func_ov004_021e3030(0);
    func_ov004_021f7f48();
    func_ov004_021f7e28();
    func_ov004_021f8be8(0xa);
    func_ov004_021e7958(func_ov004_021f411c);
}
