#include "ov004_wifi.h"

extern char data_ov004_0220ae24[];
extern void func_0208fb28(void *a, int b, u32 c);
extern void func_ov004_021e3b10(void *src, void (*callback)(void *a, int b, u32 c));

void func_ov004_021f2f48(void) {
    func_ov004_021e3b10(data_ov004_0220ae24, func_0208fb28);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
