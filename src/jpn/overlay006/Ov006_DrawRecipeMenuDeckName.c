#include "../game/ov006_core.h"

int Ov006_DrawRecipeMenuDeckName(RecipePage *page) {
    Deck *deck = Ov006_GetRecipe(&gOv006_CardStore, RECIPE_DECK, 0);
    char *tiles = G2S_GetBG3CharPtr();

    Text_InitArea(&page->text, 19, 3);
    Text_SetWidthModeForLanguage(deck->language);
    Text_SetSpaceWidth(&page->text, 5);
    Text_Draw(&page->text, deck->name, tiles + DECK_MENU_NAME_TILE * TILE_SIZE,
        75 - Text_GetWidthWithSpaces(deck->name, 12, 5) / 2, 5, 12);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
