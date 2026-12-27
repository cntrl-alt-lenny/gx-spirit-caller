#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "../game/scene2d.h"

extern void Text_FreeFonts(void);
extern void VBlank_ClearCallback(void);
extern void Main_SetTransferPoll(int value);
extern int func_0208cba8(void);
extern void Text_LoadSingleByteFonts(int mask);

#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))

void ErrorScreen_Show(int error) {
    int buffer[15];
    u32 tile;
    void *vram;
    char *text;

    Text_FreeFonts();
    Memory_FreeGroups();
    VBlank_ClearCallback();
    Main_SetTransferPoll(0);
    REG16(0x04000304) &= ~0x8000;
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    MIi_CpuClearFast(0xc0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    GX_SetBankForBG(8);
    GX_SetBankForSubBG(4);
    GX_SetGraphicsMode(1, 0, 1);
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
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    GX_DispOn();
    REG32(0x04001000) |= 0x10000;
    Text_InitArea(&gTextState, 0x1d, 0x18);
    Text_LoadSingleByteFonts(8);
    Text_SetLanguage(gSave.language);
    CardData_SetWork(buffer);
    CardData_Load(gSave.language);
    GX_LoadBGPltt(gTextPalette, 0x1e0, 0x20);
    Text_WriteMap(&gTextState, G2_GetBG1ScrPtr(), 0, 0xf);
    GXS_LoadBGPltt(gTextPalette, 0x1e0, 0x20);
    Text_WriteMap(&gTextState, G2S_GetBG1ScrPtr(), 0, 0xf);
    /* The compiler keeps the original add of zero with a byte address held as a word. */
    tile = 0;
    vram = G2_GetBG1CharPtr();
    text = GameText_Get(error + 0x320);
    tile += (u32)vram;
    Text_Draw(&gTextState, text, (char *)tile, 0x16, 0x4b, 0xe);
    CardData_Free();
    Memory_FreeGroups();
}
