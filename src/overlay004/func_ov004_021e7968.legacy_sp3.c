#include "ov004_wifi.h"

extern void func_0208c98c(void);

void func_ov004_021e7968(void)
{
    func_0208c98c();
    *(volatile u32 *)0x04001000 &= ~0x10000;
    func_ov004_0220076c();
    func_ov004_0220005c();
    func_ov004_0220013c();
    func_ov004_021f8c0c();
    func_ov004_021fe684();
    func_ov004_022003a0();
    func_ov004_021ff41c();
    func_ov004_021fed48();
    func_ov004_021fdf3c();
    func_ov004_02200c44();
    func_ov004_021ff9ec();
    func_ov004_02200844();
}
