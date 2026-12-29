#include "../game/ov006_core.h"

int Ov006_DrawRecipeListTitle(RecipePage *page) {
    char *tiles = G2S_GetBG3CharPtr();
    char *title;

    Text_InitArea(&page->text, MAP_COLUMNS, 3);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&page->text, 5);
    title = GameText_Get(gOv006_RecipePageKinds[page->purpose].title);
    Text_Draw(&page->text, title, tiles + RECIPE_TITLE_TILE * TILE_SIZE,
        128 - Text_GetWidthWithSpaces(title, 12, 5) / 2, 5, 12);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
