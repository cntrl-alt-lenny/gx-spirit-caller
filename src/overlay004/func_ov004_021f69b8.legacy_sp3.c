#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c14;

void func_ov004_021f69b8(void)
{
    data_ov004_02293c14 = 0;
    func_ov004_021f68f4();
    func_ov004_021e3e68(8);
    func_ov004_021e3834(0x38, -1, 0);
    func_ov004_021e3ac0(1);
    func_ov004_021e3a0c(0x27);
    func_ov004_021e7958(func_ov004_021f6898);
}
