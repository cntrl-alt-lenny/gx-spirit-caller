#include "../game/ov006_core.h"

/* The text layer covers the whole screen. */
int Ov006_InitListText(ListPage *page) {
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(6) | BG_MAP(6);
    REG_DB_BG3OFS = SCROLL_X(0) | SCROLL_Y(3);
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), MAP_AT(0, 25) * sizeof(u16));
    Text_InitArea(&page->text, MAP_COLUMNS, 25);
    Text_WriteMap(&page->text, G2S_GetBG3ScrPtr(), FIRST_TEXT_TILE, 1);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + TEXT_TILES(0, 0), MAP_AT(0, 25) * TILE_SIZE);
    GXS_LoadBGPltt(gTextPalette, 1 * PALETTE_SIZE, sizeof(gTextPalette));
    return 1;
}
