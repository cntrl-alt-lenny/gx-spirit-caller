#include "ov004_wifi.h"

extern char data_ov004_0220b01c[];
extern char data_ov004_0220b034[];
extern char data_ov004_0220b04c[];

void func_ov004_021f68f4(void)
{
    func_ov004_021e3b10(data_ov004_0220b01c, GX_LoadBG2Char);
    func_ov004_021e3b10(data_ov004_0220b034, GX_LoadBGPltt);
    func_ov004_021e3b10(data_ov004_0220b04c, GX_LoadBG2Scr);

    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3) | 3;
    *(volatile unsigned short *)0x0400000a = (*(volatile unsigned short *)0x0400000a & ~3) | 3;
    *(volatile unsigned short *)0x0400000c = (*(volatile unsigned short *)0x0400000c & ~3) | 3;
}
