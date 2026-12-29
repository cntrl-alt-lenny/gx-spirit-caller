#include "../game/ov006_tables.h"

/* The texts: the title, the names, one or two tabs, and at the bottom where a recipe is from. */
int Ov006_InitRecipeListText(RecipePage *page) {
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(6) | BG_MAP(6);
    REG_DB_BG3OFS = SCROLL_X(0) | SCROLL_Y(0);
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), MAP_SIZE);
    Text_InitArea(&page->text, MAP_COLUMNS, 3);
    Text_WriteMap(&page->text, G2S_GetBG3ScrPtr(), RECIPE_TITLE_TILE, 4);
    Text_InitArea(&page->text, MAP_COLUMNS, 18);
    Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(0, 3), RECIPE_NAMES_TILE, 5);
    Text_InitArea(&page->text, MAP_COLUMNS, 3);
    Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(0, 21), RECIPE_SOURCE_TILE, 6);
    if ((gOv006_RecipePageKinds[page->purpose].shows == SHOWS_BOTH ? 2 : 1) == 2) {
        Text_InitArea(&page->text, MAP_COLUMNS / 2, 3);
        Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(0, 18), RECIPE_TABS_TILE, 7);
        Text_InitArea(&page->text, MAP_COLUMNS / 2, 3);
        Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(16, 18),
            RECIPE_SECOND_TAB_TILE, 8);
    } else {
        Text_InitArea(&page->text, MAP_COLUMNS, 3);
        Text_WriteMap(&page->text, (u16 *)G2S_GetBG3ScrPtr() + MAP_AT(0, 18), RECIPE_TABS_TILE, 7);
    }
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + RECIPE_TITLE_TILE * TILE_SIZE,
        MAP_COLUMNS * 3 * TILE_SIZE);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + RECIPE_NAMES_TILE * TILE_SIZE,
        MAP_COLUMNS * 18 * TILE_SIZE);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + RECIPE_SOURCE_TILE * TILE_SIZE,
        MAP_COLUMNS * 3 * TILE_SIZE);
    MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + RECIPE_TABS_TILE * TILE_SIZE,
        MAP_COLUMNS * 3 * TILE_SIZE);
    GXS_LoadBGPltt(gOv006_RecipeTitlePalette, 4 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_RecipeNamesPalette, 5 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_RecipeLightPalette, 6 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_RecipeTabPalette, 7 * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gOv006_RecipeSecondTabPalette, 8 * PALETTE_SIZE, PALETTE_SIZE);
    return 1;
}
