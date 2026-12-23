#include "ov004_wifi.h"

extern void func_0208d0fc(int a0);
extern int func_0208cba8(void);

void func_ov004_02200558(void)
{
    func_0208d0fc(0x1f3);
    func_02094410(0, (void *)0x06800000, 0x40000);
    func_02094410(0, (void *)0x06880000, 0x24000);
    func_0208cba8();
    func_02094410(0x200, (void *)0x07000000, 0x400);
    func_02094410(0, (void *)0x05000000, 0x400);
    func_02094410(0x200, (void *)0x07000400, 0x400);
    func_02094410(0, (void *)0x05000400, 0x400);
}
