#include "ov004_wifi.h"

extern char data_ov004_0220abdc[];
extern char data_ov004_0220abf4[];
extern char data_ov004_0220ac0c[];

void func_ov004_021ec510(void)
{
    func_ov004_021e3b10(data_ov004_0220abdc, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220abf4, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220ac0c, func_0208fb28);

    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3) | 3;
    *(volatile unsigned short *)0x0400000a = (*(volatile unsigned short *)0x0400000a & ~3) | 3;
    *(volatile unsigned short *)0x0400000c = (*(volatile unsigned short *)0x0400000c & ~3) | 3;
}
