#include "ov004_wifi.h"
#include <nitro/gx.h>

#define SPRITE_MAPPING_MASK 0x300010    /* of DISPCNT */
#define SPRITE_MAPPING_1D_32K 0x10
#define SPRITE_MAPPING_1D_128K 0x200010

#define SET_LAYER(reg, map, tiles) \
    ((reg) = ((reg) & BGCNT_KEEP) | BG_MAP(map) | BG_TILES(tiles))

/* Sets up both displays, white, with nothing to see. */
void Ov004_InitDisplays(void) {
    GX_VBlankIntr(FALSE);

    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetGraphicsMode(1, 0, 0);
    SetBottomLayers(0);
    REG_DISPCNT &= ~WINDOWS_MASK;
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, 0);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_BG0CNT &= ~BGCNT_MOSAIC;
    REG_BG1CNT &= ~BGCNT_MOSAIC;
    REG_BG2CNT &= ~BGCNT_MOSAIC;
    REG_BG3CNT &= ~BGCNT_MOSAIC;
    REG_BG0OFS = 0;
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    G2x_SetPlaneBrightness(&REG_BLDCNT, UI_ALL_PLANES, UI_BRIGHTNESS_MAX);

    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    GXS_SetGraphicsMode(0);
    SetTopLayers(0);
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, 0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_32K;
    REG_DB_BG0CNT &= ~BGCNT_MOSAIC;
    REG_DB_BG1CNT &= ~BGCNT_MOSAIC;
    REG_DB_BG2CNT &= ~BGCNT_MOSAIC;
    REG_DB_BG3CNT &= ~BGCNT_MOSAIC;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, UI_ALL_PLANES, UI_BRIGHTNESS_MAX);

    SET_LAYER(REG_BG0CNT, 12, 0);
    SET_LAYER(REG_BG1CNT, 13, 2);
    SET_LAYER(REG_BG2CNT, 14, 4);
    SET_LAYER(REG_BG3CNT, 15, 4);
    SET_LAYER(REG_DB_BG0CNT, 12, 0);
    SET_LAYER(REG_DB_BG1CNT, 13, 0);
    SET_LAYER(REG_DB_BG2CNT, 14, 0);
    SET_LAYER(REG_DB_BG3CNT, 15, 0);
    /* Tiles and maps start at the beginning of video memory. */
    REG_DISPCNT &= ~0x38000000;
    REG_DISPCNT &= ~0x7000000;
    REG_POWCNT1 &= ~LCD_SWAP;

    Ov004_LoadFonts();
    Ov004_InitOam();
    Ov004_InitTiles();
    Ov004_InitSpriteLists();
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    GX_VBlankIntr(TRUE);
}
