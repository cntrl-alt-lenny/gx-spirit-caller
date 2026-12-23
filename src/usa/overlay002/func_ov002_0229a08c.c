#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
extern void func_0208e2f4(u16 *, int, int);
extern void func_02005910(void);
extern int func_0208cba8(void);
extern void func_0201d56c(int,int);
extern int NNS_G2dGetNewOamManagerInstance(void *,u16,u16,u16,u16,int);
extern void func_02001a14(int);
extern void func_02001d48(int);
extern int func_0202ada4(int);
extern void func_0202adc8(int);
extern int func_0202c43c(int);
extern void func_0202c494(void);
extern int func_02021010(void);
extern int func_0202113c(int,int);
extern int func_02021160(int,int);
extern void func_0200acf0(int);
extern int func_0200f838(u16,u16,u32,u32,u32);
extern void func_020057e4(void (*callback)(void));
extern void func_0202bb34(void);
extern void func_ov002_02299f94(void);
extern char data_ov002_022d0e9c[], data_ov002_022d0eb8[];
extern int data_ov002_022d0e5c, data_ov002_022d0e98;
extern struct { u32 unused; u32 language : 3; } data_02104e6c;
int func_ov002_0229a08c(void) {
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_0208e2f4((volatile u16 *)0x04000050,0x3f,-16);
    func_0208e2f4((volatile u16 *)0x04001050,0x3f,-16);
    MIi_CpuClearFast(0xc0,(void *)0x07000000,0x400);
    MIi_CpuClearFast(0xc0,(void *)0x07000400,0x400);
    MIi_CpuClearFast(0,(void *)0x05000000,0x400);
    MIi_CpuClearFast(0,(void *)0x05000400,0x400);
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    func_0208cba8();
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetGraphicsMode(1,0,1);
    *(volatile u32 *)0x04000540 = 2;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x100;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    GX_DispOn();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1000;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    func_0201d56c(9,2);
    *(volatile u32 *)0x04001000 |= 0x10000;
    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstance(data_ov002_022d0e9c,0,0x80,0,0x20,0);
    NNS_G2dGetNewOamManagerInstance(data_ov002_022d0eb8,0,0x80,0,0x20,1);
    func_02001a14(0x24);
    func_02001d48(data_02104e6c.language);
    func_0202ada4((int)&data_ov002_022d0e5c);
    func_0202adc8(data_02104e6c.language);
    func_0202c43c((int)&data_ov002_022d0e98);
    func_0202c494();
    func_02021010();
    func_0202113c(2,1);
    func_02021160(3,0x70);
    func_0200acf0(0x70);
    func_0200f838(3,0x10,0x18000,0,0x3000);
    func_020057e4(func_ov002_02299f94);
    func_0202bb34();
    return 1;
}


