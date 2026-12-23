#include "ov004_wifi.h"

extern char data_ov004_0220aa74[];
extern char data_ov004_0220aa88[];
extern char data_ov004_0220aaa0[];
extern char data_ov004_0220aab8[];

void func_ov004_021ef5ac(void)
{
    func_ov004_021e38fc(data_ov004_0220aa74, func_0208fe34);
    func_ov004_021e38fc(data_ov004_0220aa88, func_0208f700);
    func_ov004_021e38fc(data_ov004_0220aaa0, func_0208ff04);
    func_ov004_021e38fc(data_ov004_0220aab8, func_0208fa40);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
