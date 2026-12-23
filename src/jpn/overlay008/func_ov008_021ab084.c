#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;
extern void func_02005910(void);
extern void func_0201d56c(int arg0, int arg1);
extern int func_0208cba8(void);
extern unsigned char data_020b4634[];
void func_ov008_021ab084(void) {
    MIi_CpuClearFast(0xc0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    *(volatile u16 *)0x04000304 |= 0x8000;
    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubOBJExtPltt(0x100);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    func_0201d56c(9, 2);
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0xf80;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0xe80;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 2;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0x2d80;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 1;
    GX_SetGraphicsMode(1, 0, 1);
    GX_SetBankForBG(4);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a &= ~3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & 0x43) | 0x1f08;
    *(volatile u16 *)0x0400000c &= ~3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x1e08;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x80;
    GX_LoadBGPltt(data_020b4634, 0, 0x20);
    GX_LoadBGPltt(data_020b4634, 0x20, 0x20);
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    GX_DispOn();
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 |= 0x10000;
}
