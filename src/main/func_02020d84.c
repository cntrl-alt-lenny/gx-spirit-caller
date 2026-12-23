#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 a,b; char pad8[0x14]; struct {u32 low8:8; u32:24;}; char pad20[4]; struct {u32:17;u32 mid4:4;u32:11;}; } state_t;
typedef struct {u32 f_0,f_4;} Dims02001e94;
extern char data_02102c90[];
extern char data_020b4728[];
extern struct {u32 a; u32 mode:3; u32:29;} data_02104f4c;
extern void func_02001ba4(void);
extern void func_02006918(void);
extern void func_020058b4(void);
extern void func_020058f0(int value);
extern void func_0200592c(void);
extern int func_0208cc90(void);
extern void func_02001d0c(state_t *p,int a,int b);
extern void func_02001b18(int mask);
extern void func_02001d68(int arg);
extern int func_0202adf8(int a0);
extern void func_0202ae1c(int arg0);
extern void func_02001e94(Dims02001e94 *p,u16 *dst,int val,int shift);
extern char *func_0202c0c0(int id);
extern void func_02004f58(int a,char *b,int c,int d,int e,int f);
extern void func_0202af40(void);
#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))
void func_02020d84(int arg) {
    char buffer[60];
    int tile;
    int vram;
    char *text;
    func_02001ba4();
    func_02006918();
    func_020058b4();
    func_020058f0(0);
    REG16(0x04000304) &= ~0x8000;
    func_0200592c();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    func_0208cc90();
    MIi_CpuClearFast(0xc0,(void *)0x07000000,0x400);
    MIi_CpuClearFast(0xc0,(void *)0x07000400,0x400);
    MIi_CpuClearFast(0,(void *)0x05000000,0x400);
    MIi_CpuClearFast(0,(void *)0x05000400,0x400);
    GX_SetBankForBG(8);
    GX_SetBankForSubBG(4);
    GX_SetGraphicsMode(1,0,1);
    REG32(0x04000000) = (REG32(0x04000000) & ~0x1f00) | 0x200;
    REG32(0x04000000) &= ~0xe000;
    REG32(0x04001000) &= ~0xe000;
    REG32(0x04000000) &= ~0x07000000;
    REG32(0x04000000) &= ~0x38000000;
    REG32(0x04000014) = 0;
    REG16(0x0400000a) = (REG16(0x0400000a) & 0x43) | 4;
    GXS_SetGraphicsMode(0);
    REG32(0x04001000) = (REG32(0x04001000) & ~0x1f00) | 0x200;
    REG32(0x04001014) = 0;
    REG16(0x0400100a) = (REG16(0x0400100a) & 0x43) | 4;
    REG16(0x04000050) = 0;
    REG16(0x04001050) = 0;
    GXx_SetMasterBrightness_((u16 *)0x0400006c,0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
    GX_DispOn();
    REG32(0x04001000) |= 0x10000;
    func_02001d0c((state_t *)data_02102c90,0x1d,0x18);
    func_02001b18(8);
    func_02001d68(data_02104f4c.mode);
    func_0202adf8((int)buffer);
    func_0202ae1c(data_02104f4c.mode);
    GX_LoadBGPltt(data_020b4728,0x1e0,0x20);
    func_02001e94((Dims02001e94 *)data_02102c90,G2_GetBG1ScrPtr(),0,0xf);
    GXS_LoadBGPltt(data_020b4728,0x1e0,0x20);
    func_02001e94((Dims02001e94 *)data_02102c90,G2S_GetBG1ScrPtr(),0,0xf);
    tile = 0;
    vram = G2_GetBG1CharPtr();
    text = func_0202c0c0(arg+0x320);
    tile += vram;
    func_02004f58((int)data_02102c90,text,tile,0x16,0x4b,0xe);
    func_0202af40();
    func_02006918();
}
