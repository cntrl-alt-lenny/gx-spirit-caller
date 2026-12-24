#include "../game/ov006_core.h"

/* The name is on BG2 of the main engine, the percentage and the text about the pack on BG3. */
int Ov006_InitPackInfoText(PackInfo *info) {
    REG_BG2CNT = REG_BG2CNT & ~BGCNT_PRIORITY;
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_TILES(0) | BG_MAP(14);
    REG_BG3CNT = REG_BG3CNT & ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_TILES(0) | BG_MAP(15);
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), MAP_SIZE);
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), MAP_SIZE);
    Text_InitArea(&info->text, MAP_COLUMNS, 3);
    Text_WriteMap(&info->text, G2_GetBG2ScrPtr(), INFO_NAME_TILE, 1);
    Text_InitArea(&info->text, MAP_COLUMNS, 2);
    Text_WriteMap(&info->text, (u16 *)G2_GetBG3ScrPtr() + MAP_AT(0, 22), INFO_PERCENT_TILE, 2);
    Text_InitArea(&info->text, INFO_TEXT_WIDTH, INFO_TEXT_HEIGHT);
    Text_WriteMap(&info->text, (u16 *)G2_GetBG3ScrPtr() + MAP_AT(12, 3), INFO_TEXT_TILE, 2);
    GX_LoadBGPltt(gTextPalette, 1 * PALETTE_SIZE, sizeof(gTextPalette));
    GX_LoadBGPltt(gTextPalette, 2 * PALETTE_SIZE, sizeof(gTextPalette));
    return 1;
}
