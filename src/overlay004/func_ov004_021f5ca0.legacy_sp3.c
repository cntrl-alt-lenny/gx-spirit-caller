#include "ov004_wifi.h"

extern char data_ov004_0220af9c[];
extern char data_ov004_0220afb4[];
extern char data_ov004_0220afcc[];

void func_ov004_021f5ca0(void)
{
    func_ov004_021e3b10(data_ov004_0220af9c, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220afb4, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220afcc, func_0208fb28);

    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3) | 3;
    *(volatile unsigned short *)0x0400000a = (*(volatile unsigned short *)0x0400000a & ~3) | 3;
    *(volatile unsigned short *)0x0400000c = (*(volatile unsigned short *)0x0400000c & ~3) | 3;
}
