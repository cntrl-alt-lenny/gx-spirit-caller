#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 a,b; char pad8[0x14]; struct {u32 low8:8; u32:24;}; char pad20[4]; struct {u32:17;u32 mid4:4;u32:11;}; } state_t;
typedef struct {u32 f_0,f_4;} Dims02001e94;
extern char data_02102bb0[];
extern char data_020b4634[];
extern struct {u32 a; u32 mode:3; u32:29;} data_02104e6c;
extern void func_02001b84(void);
extern void func_020068fc(void);
extern void func_02005898(void);
extern void func_020058d4(int value);
extern void func_02005910(void);
extern int func_0208cba8(void);
extern void func_02001cec(state_t *p,int a,int b);
extern void func_02001af8(int mask);
extern void func_02001d48(int arg);
extern int func_0202ada4(int a0);
extern void func_0202adc8(int arg0);
extern void func_02001e74(Dims02001e94 *p,u16 *dst,int val,int shift);
extern char *func_0202c06c(int id);
extern void func_02004f3c(int a,char *b,int c,int d,int e,int f);
extern void func_0202aeec(void);
#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))
void func_02020d30(int arg) {
    char buffer[60];
    int tile;
    int vram;
    char *text;
    func_02001b84();
    func_020068fc();
    func_02005898();
    func_020058d4(0);
    REG16(0x04000304) &= ~0x8000;
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    func_0208cba8();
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
    func_02001cec((state_t *)data_02102bb0,0x1d,0x18);
    func_02001af8(8);
    func_02001d48(data_02104e6c.mode);
    func_0202ada4((int)buffer);
    func_0202adc8(data_02104e6c.mode);
    GX_LoadBGPltt(data_020b4634,0x1e0,0x20);
    func_02001e74((Dims02001e94 *)data_02102bb0,G2_GetBG1ScrPtr(),0,0xf);
    GXS_LoadBGPltt(data_020b4634,0x1e0,0x20);
    func_02001e74((Dims02001e94 *)data_02102bb0,G2S_GetBG1ScrPtr(),0,0xf);
    tile = 0;
    vram = G2_GetBG1CharPtr();
    text = func_0202c06c(arg+0x320);
    tile += vram;
    func_02004f3c((int)data_02102bb0,text,tile,0x16,0x4b,0xe);
    func_0202aeec();
    func_020068fc();
}
