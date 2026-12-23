#include "ov004_wifi.h"

extern char data_ov004_0220acd4[];
extern char data_ov004_0220ace8[];
extern char data_ov004_0220ad00[];
extern char data_ov004_0220ad18[];
extern void func_0208ff1c(void *a, int b, u32 n);

void func_ov004_021ef80c(void)
{
    func_ov004_021e3b10(data_ov004_0220acd4, func_0208ff1c);
    func_ov004_021e3b10(data_ov004_0220ace8, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220ad00, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220ad18, func_0208fb28);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
