#include "ov004_wifi.h"

extern char data_ov004_0220ade0[];
extern char data_ov004_0220adf8[];
extern char data_ov004_0220ae10[];

void func_ov004_021f2aa0(void)
{
    func_ov004_021e3b10(data_ov004_0220ade0, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220adf8, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220ae10, func_0208fb28);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
