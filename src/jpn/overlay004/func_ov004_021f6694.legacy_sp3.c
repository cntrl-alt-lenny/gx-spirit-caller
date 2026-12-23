#include "ov004_wifi.h"

extern char data_ov004_0220adbc[];
extern char data_ov004_0220add4[];
extern char data_ov004_0220adec[];

void func_ov004_021f6694(void)
{
    func_ov004_021e38fc(data_ov004_0220adbc, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220add4, GX_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220adec, GX_LoadBG2Scr);

    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3) | 3;
    *(volatile unsigned short *)0x0400000a = (*(volatile unsigned short *)0x0400000a & ~3) | 3;
    *(volatile unsigned short *)0x0400000c = (*(volatile unsigned short *)0x0400000c & ~3) | 3;
}
