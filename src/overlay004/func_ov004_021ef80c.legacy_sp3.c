#include "ov004_wifi.h"

extern char data_ov004_0220acd4[];
extern char data_ov004_0220ace8[];
extern char data_ov004_0220ad00[];
extern char data_ov004_0220ad18[];

void func_ov004_021ef80c(void)
{
    func_ov004_021e3b10(data_ov004_0220acd4, GX_LoadOBJPltt);
    func_ov004_021e3b10(data_ov004_0220ace8, GX_LoadBG2Char);
    func_ov004_021e3b10(data_ov004_0220ad00, GX_LoadBGPltt);
    func_ov004_021e3b10(data_ov004_0220ad18, GX_LoadBG2Scr);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
