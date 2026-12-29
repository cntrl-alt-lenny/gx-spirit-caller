#include "../game/ov006_tables.h"

/* The line at the bottom: what the button at the cursor does. */
int Ov006_DrawRecipeMenuHelp(RecipePage *page) {
    char *tiles = G2S_GetBG3CharPtr();
    char *string;

    MIi_CpuClearFast(0, tiles + DECK_MENU_HELP_TILE * TILE_SIZE, MAP_COLUMNS * 3 * TILE_SIZE);
    Text_InitArea(&page->text, MAP_COLUMNS, 3);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&page->text, 5);
    string = GameText_Get(gOv006_RecipeMenuTexts[DECK_MENU_BUTTON(page->column, page->row)]);
    Text_Draw(&page->text, string, tiles + DECK_MENU_HELP_TILE * TILE_SIZE,
        116 - Text_GetWidthWithSpaces(string, 12, 5) / 2, 7, 12);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
