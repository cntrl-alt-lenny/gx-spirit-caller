#include "../game/ov021_core.h"
#include <nitro/gx.h>

extern void func_0200acf0(int count);           /* makes room for 3D objects */
extern int func_0200f838(int banks, int paletteBanks, int size, int source, int paletteSize);
extern void func_020057ac(int delay, int rate); /* of held keys that repeat */

/* The two bits of SWAP_BUFFERS, sent by Ov021_DrawScripts. */
extern int data_02103cc0;                       /* sort transparent polygons by hand */
extern int data_020c3d68;                       /* depth buffer with W */

/* Clears the video memory, shares it out and starts the script player. The credits always use
 * 3D, for the cards. */
int Ov021_InitScreens(int use3d) {
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    func_02005910();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    func_0208cba8();
    if (use3d != 0) {
        GX_SetBankForBG(VRAM_F | VRAM_G);
        GX_SetBankForOBJ(VRAM_B);
        GX_SetBankForTex(VRAM_A | VRAM_D);
        GX_SetBankForTexPltt(VRAM_E);
        GX_SetBankForSubBG(VRAM_C);
        GX_SetBankForSubBGExtPltt(VRAM_H);
        GX_SetGraphicsMode(1, 0, 1);
        GXS_SetGraphicsMode(0);
    } else {
        GX_SetBankForBG(VRAM_A);
        GX_SetBankForOBJ(VRAM_B);
        GX_SetBankForBGExtPltt(VRAM_F);
        GX_SetBankForOBJExtPltt(VRAM_G);
        GX_SetBankForSubBG(VRAM_C);
        GX_SetBankForSubOBJ(VRAM_D);
        GX_SetBankForSubBGExtPltt(VRAM_H);
        GX_SetBankForSubOBJExtPltt(VRAM_I);
        GX_SetGraphicsMode(1, 0, 0);
        GXS_SetGraphicsMode(0);
    }
    *(u16 *)0x04000304 &= ~LCD_SWAP;            /* the main engine shows the lower screen */
    *(u32 *)0x04000000 &= ~PLANES_MASK;
    GX_DispOn();
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT |= DISPLAY_ON;
    data_02103cc0 = 1;
    data_020c3d68 = 0;

    func_02021010();
    func_0202113c(0, 1);
    func_0202113c(1, use3d == 0 ? 1 : 0);       /* 1 leaves the 3D objects out */
    func_02021160(OBJECT_3D, 32);
    if (use3d != 0) {
        func_0200acf0(32);
        func_0200f838(VRAM_A | VRAM_D, VRAM_E, 0x18000, 0, 0x3000);
    }
    func_020057ac(20, 1);
    gOv021_Credits.use3d = use3d;
    return 1;
}
