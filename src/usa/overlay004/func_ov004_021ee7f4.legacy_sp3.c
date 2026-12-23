#include "ov004_wifi.h"

extern char data_ov004_0220aa04[];
extern char data_ov004_0220aa18[];
extern char data_ov004_0220aa30[];
extern char data_ov004_0220aa48[];

void func_ov004_021ee7f4(void)
{
    func_ov004_021e38fc(data_ov004_0220aa04, GX_LoadOBJPltt);
    func_ov004_021e38fc(data_ov004_0220aa18, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220aa30, GX_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220aa48, GX_LoadBG2Scr);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
