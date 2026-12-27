#include "../game/ov006_core.h"

/* Chooses the background: shared value 2 is the page, 3 the picture for the open list. */
int Ov006_UpdateListBackground(ListPage *page) {
    void *background;
    int picture;

    background = Script_FindObject(page->script, OBJECT_BACKGROUND, 0);

    switch (page->mode) {
    case PAGE_TRADE_LIST:
    case PAGE_RECIPE:
    case PAGE_LIMIT_LIST:
    case PAGE_CARD_LIST:
    default:
        picture = page->list;
        break;
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
        picture = page->list;
        if (picture == 4) {
            picture = page->listBefore + 4;
        }
        break;
    case PAGE_SIDE_EXCHANGE:
        if (page->timed != 0) {
            picture = (page->list == LIST_DECK) ? 2 : 3;
        } else {
            picture = (page->list == LIST_DECK) ? 0 : 1;
        }
        break;
    }

    ScriptObject_SetValue(background, VALUE_FLAGS, 0x801);
    Script_SetSharedValue(2, page->mode);
    Script_SetSharedValue(3, picture);
    return 1;
}
