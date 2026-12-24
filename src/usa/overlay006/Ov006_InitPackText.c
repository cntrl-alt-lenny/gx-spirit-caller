#include "../game/ov006_tables.h"

int Ov006_InitPackText(PackPage *page) {
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(6) | BG_MAP(6);
    REG_DB_BG3OFS = SCROLL_X(0) | SCROLL_Y(0);
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), MAP_SIZE);
    Text_InitArea(&page->text, MAP_COLUMNS, 3);
    Text_WriteMap(&page->text, G2S_GetBG3ScrPtr(), PACK_TITLE_TILE, 4);
    Text_InitArea(&page->text, MAP_COLUMNS, 18);
    Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(0, 3), PACK_NAMES_TILE, 5);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + PACK_TITLE_TILE * TILE_SIZE,
        MAP_COLUMNS * 3 * TILE_SIZE);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + PACK_NAMES_TILE * TILE_SIZE,
        MAP_COLUMNS * 18 * TILE_SIZE);
    GXS_LoadBGPltt(gOv006_PackTitlePalette, 4 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_PackNamesPalette, 5 * PALETTE_SIZE, PALETTE_SIZE);
    return 1;
}
