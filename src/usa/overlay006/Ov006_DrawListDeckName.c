#include "../game/ov006_core.h"

int Ov006_DrawListDeckName(ListPage *page) {
    Deck *deck = Ov006_GetRecipe(&gOv006_CardStore, RECIPE_DECK, 0);
    char *tiles = (char *)G2S_GetBG3CharPtr() + TEXT_TILES(0, 0);
    int width;
    int x;
    int y;

    Text_SetWidthModeForLanguage(deck->language);
    Text_SetSpaceWidth(&page->text, 5);
    width = Text_GetWidthWithSpaces(deck->name, 12, 5);
    switch (page->mode) {
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
        x = 107;
        y = 3;
        break;
    default:
        x = 165 - width / 2;
        y = 12;
    }
    Text_Draw(&page->text, deck->name, tiles, x, y, 12);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
