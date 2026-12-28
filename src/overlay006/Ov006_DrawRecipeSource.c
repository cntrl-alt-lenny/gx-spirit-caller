#include "game/ov006_core.h"

extern const char gOv006_FormatRecipeSource[];
extern unsigned int Recipe_GetNumberOfPerson(int person);          /* the number of a recipe, from 1 */
extern int Duelist_GetPerson(int duelist);          /* one number for all the looks of a duelist */
#define DUELISTS 96

/* The duelist who has given the player the sample recipe at the cursor. */
int Ov006_DrawRecipeSource(RecipePage *page) {
    CardStore *store = &gOv006_CardStore;
    char *tiles = (char *)G2S_GetBG3CharPtr() + RECIPE_SOURCE_TILE * TILE_SIZE;
    Deck *recipe;
    RecipeKind kind;
    int first;
    int row;
    int recipeNumber;
    int i;
    int duelist;
    int found;
    int x;
    char *name;
    char *label;
    char text[64];

    MIi_CpuClearFast(0, tiles, MAP_COLUMNS * 3 * TILE_SIZE);
    Text_InitArea(&page->text, MAP_COLUMNS, 18);
    kind = GetRecipeKind(page);
    if (kind != RECIPE_SAMPLE) {
        return 1;
    }
    first = page->places[page->kind].first;
    row = page->places[page->kind].row;
    if (!Ov006_HasRecipe(store, kind, first + row, 0)) {
        return 1;
    }
    recipe = Ov006_GetRecipe(store, kind, first + row);
    found = 0;
    recipeNumber = Ov006_GetRecipeNumber(store, kind, first + row);
    for (i = 0; i < DUELISTS; i++) {
        int number = Recipe_GetNumberOfPerson(Duelist_GetPerson(i)) - 1;

        if (number >= 0 && number == recipeNumber) {
            duelist = i;
            found = 1;
            break;
        }
    }
    if (found) {
        Text_SetLanguage(recipe->language);
        Text_SetSpaceWidth(&page->text, 5);
        label = GameText_Get(TEXT_RECEIVED_FROM);
        if (duelist == 0) {
            name = gSave.name;
        } else {
            name = GameText_Get(duelist + TEXT_DUELISTS);
        }
        if (gSave.language == LANGUAGE_JAPANESE) {
            OS_SPrintf(text, gOv006_FormatRecipeSource, label, name);
            Text_Draw(&page->text, text, tiles, 6, 6, 12);
        } else {
            Text_Draw(&page->text, label, tiles, 6, 0, 12);
            x = 170 - Text_GetWidthWithSpaces(name, 12, 5);
            if (x < 1) {
                x = 1;
            }
            Text_Draw(&page->text, name, tiles, x, 12, 12);
        }
        Text_SetSpaceWidth(&page->text, -1);
    }
    return 1;
}
