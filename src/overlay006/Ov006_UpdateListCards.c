#include "game/ov006_strings.h"
#include "game/ov006_core.h"

/* The pictures of the cards, one sprite for each. They lie in a ring of rows, so that after a step
 * up or down only one row has to be loaded. */
int Ov006_UpdateListCards(ListPage *page) {
    int flags;
    ListView *view = &page->views[page->list];
    int shown;
    int j;
    void *sprite;
    int ring;
    int columns;
    int index;
    int card;
    int i;
    int x;
    int y;
    int rows;
    int amount;
    int picture;

    Ov006_UpdateListView(page);
    ScriptObject_SetValue(Script_FindObject(page->script, OBJECT_SPRITE, 2), VALUE_FLAGS, 1);
    columns = view->pictures ? LIST_COLUMNS : 1;
    rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < columns; j++) {
            index = i * columns + j;
            shown = columns * (view->first + i) + j;
            ring = columns * ((view->first + i) % rows) + j;
            card = Ov006_GetShownCard(&gOv006_CardStore, page->list, shown, view->pictures);
            amount = Ov006_GetCardAmount(&gOv006_CardStore, page->list, card);
            flags = 0;
            if (shown < view->count) {
                flags |= OBJECT_SHOWN;
                if (page->keepPictures == 0) {
                    flags |= 0xc0;
                    if (page->rowsToLoad == 0 || (page->rowsToLoad & (1 << i))) {
                        flags |= 0x200;
                    }
                }
            }
            if (amount == 0) {
                flags |= OBJECT_OFF;
            }
            sprite = Script_FindObject(page->script, OBJECT_SPRITE, ring + LIST_SPRITE_FIRST_CARD);
            if (page->list == LIST_RELATED) {
                x = j * LIST_CARD_STEP + 14;
                y = i * LIST_ROW_STEP + 86;
            } else {
                x = j * LIST_CARD_STEP + 14;
                y = i * LIST_ROW_STEP + 54;
            }
            ScriptObject_SetValue(sprite, VALUE_PICTURE, index + 1);
            ScriptObject_SetValue(sprite, VALUE_X, x);
            ScriptObject_SetValue(sprite, VALUE_Y, y);
            ScriptObject_SetValue(sprite, VALUE_PRIORITY, 3);
            ScriptObject_SetValue(sprite, VALUE_ORDER, 1);
            ScriptObject_SetValue(sprite, VALUE_FLAGS, flags);
            if (page->mode == PAGE_CARD_LIST && Card_WasObtained(card) == 0) {
                picture = 0;
            } else {
                picture = Ov006_GetShownCard(&gOv006_CardStore, page->list, shown, view->pictures);
            }
            OS_SPrintf(page->cardPaths[i * columns + j], gOv006_PathSmallCard, picture);
        }
    }
    if (page->list == LIST_RELATED) {
        index = columns * rows;
        picture = page->relatedTo;
        sprite = Script_FindObject(page->script, OBJECT_SPRITE, index + LIST_SPRITE_FIRST_CARD);
        ScriptObject_SetValue(sprite, VALUE_PICTURE, index + 1);
        ScriptObject_SetValue(sprite, VALUE_X, 14);
        ScriptObject_SetValue(sprite, VALUE_Y, 54);
        ScriptObject_SetValue(sprite, VALUE_PRIORITY, 3);
        ScriptObject_SetValue(sprite, VALUE_ORDER, 1);
        ScriptObject_SetValue(sprite, VALUE_FLAGS, 0x2c1);
        OS_SPrintf(page->cardPaths[index], gOv006_PathSmallCard, picture);
    }
    for (i = index + 1; i < LIST_ROWS * LIST_COLUMNS; i++) {
        ScriptObject_SetValue(
            Script_FindObject(page->script, OBJECT_SPRITE, i + LIST_SPRITE_FIRST_CARD),
            VALUE_FLAGS, 0);
    }
    page->rowsToLoad = 0;
    page->keepPictures = 0;
    return 1;
}
