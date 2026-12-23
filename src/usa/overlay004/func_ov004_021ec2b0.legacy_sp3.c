#include "ov004_wifi.h"

extern char data_ov004_0220a97c[];
extern char data_ov004_0220a994[];
extern char data_ov004_0220a9ac[];

void func_ov004_021ec2b0(void)
{
    func_ov004_021e38fc(data_ov004_0220a97c, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220a994, GX_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220a9ac, GX_LoadBG2Scr);

    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3) | 3;
    *(volatile unsigned short *)0x0400000a = (*(volatile unsigned short *)0x0400000a & ~3) | 3;
    *(volatile unsigned short *)0x0400000c = (*(volatile unsigned short *)0x0400000c & ~3) | 3;
}
