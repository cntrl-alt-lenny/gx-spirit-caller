#include "../game/ov006_tables.h"

enum { TITLE_COLUMNS = 13, NAME_COLUMNS = MAP_COLUMNS - TITLE_COLUMNS };

/* Three texts: the title, the name of the deck beside it, and the help at the bottom. */
int Ov006_InitRecipeMenuText(RecipePage *page) {
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(6) | BG_MAP(6);
    REG_DB_BG3OFS = SCROLL_X(0) | SCROLL_Y(0);
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), MAP_SIZE);
    Text_InitArea(&page->text, TITLE_COLUMNS, 3);
    Text_WriteMap(&page->text, G2S_GetBG3ScrPtr(), DECK_MENU_TITLE_TILE, 4);
    Text_InitArea(&page->text, NAME_COLUMNS, 3);
    Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(TITLE_COLUMNS, 0),
        DECK_MENU_NAME_TILE, 5);
    Text_InitArea(&page->text, MAP_COLUMNS, 3);
    Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(0, 21), DECK_MENU_HELP_TILE, 6);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + DECK_MENU_TITLE_TILE * TILE_SIZE,
        TITLE_COLUMNS * 3 * TILE_SIZE);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + DECK_MENU_NAME_TILE * TILE_SIZE,
        NAME_COLUMNS * 3 * TILE_SIZE);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + DECK_MENU_HELP_TILE * TILE_SIZE,
        MAP_COLUMNS * 3 * TILE_SIZE);
    GXS_LoadBGPltt(gOv006_MenuTitlePalette, 4 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_RecipeLightPalette, 5 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_MenuHelpPalette, 6 * PALETTE_SIZE, PALETTE_SIZE);
    return 1;
}
