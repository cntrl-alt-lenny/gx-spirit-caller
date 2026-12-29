#include "../game/ov006_core.h"

int Ov006_DrawRecipeNames(RecipePage *page) {
    char *tiles = G2S_GetBG3CharPtr();
    ListPlace *place = &page->places[page->kind];
    RecipeKind kind;
    int i;
    int y;

    MIi_CpuClearFast(0, tiles + RECIPE_NAMES_TILE * TILE_SIZE, MAP_COLUMNS * 18 * TILE_SIZE);
    Text_InitArea(&page->text, MAP_COLUMNS, 18);
    kind = GetRecipeKind(page);
    for (i = 0, y = 9; i < RECIPE_ROWS; i++, y += RECIPE_ROW_HEIGHT) {
        int first = place->first;

        if (Ov006_HasRecipe(&gOv006_CardStore, kind, first + i, 0)) {
            Deck *recipe = Ov006_GetRecipe(&gOv006_CardStore, kind, first + i);

            Text_SetWidthModeForLanguage(recipe->language);
            Text_SetSpaceWidth(&page->text, 5);
            Text_Draw(&page->text, recipe->name, tiles + RECIPE_NAMES_TILE * TILE_SIZE, 22, y,
                12);
            Text_SetSpaceWidth(&page->text, -1);
        }
    }
    return 1;
}
