/* func_ov006_021b3b40: per-state "full init" — bind the four VRAM banks, reset
 * the engines, then configure the 2D engines one of two ways per the arg, blank
 * the main display mode, switch the sub engine into its display mode, prime the
 * two render flags, and arm the frame/HBlank IRQs; finally stash the arg in the
 * state struct's +8 word. Returns 1. 0x220 "full init" family — 7 members
 * differing ONLY in the trailing per-state struct pointer (ov006_core.h). */
#include <nitro/gx.h>
#include <nitro/mi.h>

extern void func_0200592c(void);
extern void func_0208cc90(void);
extern void func_02021064(void);
extern void func_02021190(int, int);
extern void func_020211b4(int, int);
extern void func_0200ad0c(int);
extern void func_0200f854(int, int, int, int, int);
extern void func_020057c8(int, int);
extern int  data_02103da0[];
extern int  data_020c3e48[];
extern int  data_ov006_0224f248[];

int func_ov006_021b3b40(int a) {
    MIi_CpuClearFast(0xc0, 0x7000000, 0x400);
    MIi_CpuClearFast(0xc0, 0x7000400, 0x400);
    MIi_CpuClearFast(0, 0x5000000, 0x400);
    MIi_CpuClearFast(0, 0x5000400, 0x400);
    func_0200592c();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, 0x6800000, 0xa4000);
    func_0208cc90();
    if (a != 0) {
        GX_SetBankForBG(0x60);
        GX_SetBankForTex(3);
        GX_SetBankForTexPltt(0x10);
        GX_SetBankForSubBG(4);
        GX_SetBankForSubOBJ(8);
        GX_SetBankForSubBGExtPltt(0x80);
        GX_SetBankForSubOBJExtPltt(0x100);
        GX_SetGraphicsMode(1, 0, 1);
        GXS_SetGraphicsMode(0);
    } else {
        GX_SetBankForBG(1);
        GX_SetBankForOBJ(2);
        GX_SetBankForBGExtPltt(0x20);
        GX_SetBankForOBJExtPltt(0x40);
        GX_SetBankForSubBG(4);
        GX_SetBankForSubOBJ(8);
        GX_SetBankForSubBGExtPltt(0x80);
        GX_SetBankForSubOBJExtPltt(0x100);
        GX_SetGraphicsMode(1, 0, 0);
        GXS_SetGraphicsMode(0);
    }
    *(volatile unsigned short *)0x04000304 |= 0x8000;
    *(volatile unsigned long *)0x04000000 &= ~0x1f00;
    GX_DispOn();
    *(volatile unsigned long *)0x04001000 &= ~0x1f00;
    *(volatile unsigned long *)0x04001000 |= 0x10000;
    data_02103da0[0] = 1;
    data_020c3e48[0] = 0;
    func_02021064();
    func_02021190(0, 1);
    func_02021190(1, a == 0 ? 1 : 0);
    func_020211b4(3, 8);
    func_020211b4(5, 0xa8);
    if (a != 0) {
        func_0200ad0c(8);
        func_0200f854(3, 0x10, 0x18000, 0, 0x3000);
    }
    func_020057c8(0x14, 1);
    data_ov006_0224f248[2] = a;
    return 1;
}
