#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 a,b; char pad8[0x14]; struct {u32 low8:8; u32:24;}; char pad20[4]; struct {u32:17;u32 mid4:4;u32:11;}; } state_t;
typedef struct {u32 f_0,f_4;} Dims02001e94;
extern char gTextState[];
extern char gTextPalette[];
extern struct {u32 a; u32 mode:3; u32:29;} gSave;
extern void Text_FreeFonts(void);
extern void Memory_FreeGroups(void);
extern void VBlank_ClearCallback(void);
extern void func_020058d4(int value);
extern void Screen_Reset(void);
extern int func_0208cba8(void);
extern void Text_InitArea(state_t *p,int a,int b);
extern void func_02001af8(int mask);
extern void Text_SetLanguage(int arg);
extern int CardData_SetWork(int a0);
extern void CardData_Load(int arg0);
extern void Text_WriteMap(Dims02001e94 *p,u16 *dst,int val,int shift);
extern char *GameText_Get(int id);
extern void Text_Draw(int a,char *b,int c,int d,int e,int f);
extern void CardData_Free(void);
#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))
void ErrorScreen_Show(int arg) {
    char buffer[60];
    int tile;
    int vram;
    char *text;
    Text_FreeFonts();
    Memory_FreeGroups();
    VBlank_ClearCallback();
    func_020058d4(0);
    REG16(0x04000304) &= ~0x8000;
    Screen_Reset();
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
    Text_InitArea((state_t *)gTextState,0x1d,0x18);
    func_02001af8(8);
    Text_SetLanguage(gSave.mode);
    CardData_SetWork((int)buffer);
    CardData_Load(gSave.mode);
    GX_LoadBGPltt(gTextPalette,0x1e0,0x20);
    Text_WriteMap((Dims02001e94 *)gTextState,G2_GetBG1ScrPtr(),0,0xf);
    GXS_LoadBGPltt(gTextPalette,0x1e0,0x20);
    Text_WriteMap((Dims02001e94 *)gTextState,G2S_GetBG1ScrPtr(),0,0xf);
    tile = 0;
    vram = G2_GetBG1CharPtr();
    text = GameText_Get(arg+0x320);
    tile += vram;
    Text_Draw((int)gTextState,text,tile,0x16,0x4b,0xe);
    CardData_Free();
    Memory_FreeGroups();
}
