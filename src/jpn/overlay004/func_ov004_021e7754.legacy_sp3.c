#include "ov004_wifi.h"

extern void func_0208c8a4(void);

void func_ov004_021e7754(void)
{
    func_0208c8a4();
    *(volatile u32 *)0x04001000 &= ~0x10000;
    func_ov004_0220050c();
    func_ov004_021ffdfc();
    func_ov004_021ffedc();
    func_ov004_021f89ac();
    func_ov004_021fe424();
    func_ov004_02200140();
    func_ov004_021ff1bc();
    func_ov004_021feae8();
    func_ov004_021fdcdc();
    func_ov004_022009e4();
    func_ov004_021ff78c();
    func_ov004_022005e4();
}
