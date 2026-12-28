#include "../game/ov008_core.h"

/* Clears the video memory and sets both screens up: the 3D engine on the upper one, the shop on the
 * lower one. */
void Ov008_InitScreens(void) {
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    REG_POWCNT1 |= LCD_SWAP;

    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_MAP(15) | BG_256_COLOURS;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_MAP(14) | BG_256_COLOURS;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_MAP(13) | BG_256_COLOURS;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;

    GX_SetGraphicsMode(1, 0, 1);
    GX_SetBankForBG(VRAM_C);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForTex(VRAM_A | VRAM_B);
    GX_SetBankForTexPltt(VRAM_E);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT &= ~BGCNT_PRIORITY;
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_MAP(31) | BG_TILES(2);
    REG_BG2CNT &= ~BGCNT_PRIORITY;
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_MAP(30) | BG_TILES(2);
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS;
    GX_LoadBGPltt(gTextPalette, 0, PALETTE_SIZE);
    GX_LoadBGPltt(gTextPalette, PALETTE_SIZE, PALETTE_SIZE);
    REG_DISPCNT &= ~PLANES_MASK;
    GX_DispOn();
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT |= DISPLAY_ON;
}
