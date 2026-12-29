#include "../game/ov006_core.h"

/* The tab at the back is one pixel lower. */
int Ov006_DrawRecipeTabNames(RecipePage *page) {
    char *tiles = (char *)G2S_GetBG3CharPtr() + RECIPE_TABS_TILE * TILE_SIZE;
    int tabs;
    char *string;
    int x;
    int i;

    MIi_CpuClearFast(0, tiles, MAP_COLUMNS * 3 * TILE_SIZE);
    tabs = (gOv006_RecipePageKinds[page->purpose].shows == SHOWS_BOTH) ? 2 : 1;
    if (tabs == 2) {
        int size = 12;

        Text_InitArea(&page->text, MAP_COLUMNS / 2, 3);
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpaceWidth(&page->text, 5);
        for (i = 0; i < RECIPE_KINDS; i++) {
            int width;
            int y;

            string = GameText_Get(i + TEXT_MY_RECIPE);
            width = Text_GetWidthWithSpaces(string, size, 5);
            x = (i == 0 ? 67 : 59) - width / 2;
            y = i == page->kind ? 5 : 6;
            x = x + (gSave.language == LANGUAGE_JAPANESE ? 4 : 6);
            Text_Draw(&page->text, string,
                tiles + (i == 0 ? 0 : MAP_COLUMNS / 2 * 3 * TILE_SIZE), x, y, size);
        }
        Text_SetSpaceWidth(&page->text, -1);
    } else {
        Text_InitArea(&page->text, MAP_COLUMNS, 3);
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpaceWidth(&page->text, 5);
        string = GameText_Get(TEXT_MY_RECIPE);
        Text_Draw(&page->text, string, tiles, 128 - Text_GetWidthWithSpaces(string, 12, 5) / 2, 5, 12);
        Text_SetSpaceWidth(&page->text, -1);
    }
    return 1;
}
