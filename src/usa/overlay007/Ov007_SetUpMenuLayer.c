#include "../game/ov007_core.h"

int Ov007_SetUpMenuLayer(EffectMenu *menu) {
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(6);
    REG_DB_BG3OFS = SCROLL_X(0) | SCROLL_Y(0);
    Text_InitArea(&menu->text, MAP_COLUMNS, 24);
    Text_WriteMap(&menu->text, G2S_GetBG3ScrPtr(), 0, 15);
    GXS_LoadBGPltt(gTextPalette, 15 * PALETTE_SIZE, PALETTE_SIZE);
    return 1;
}
