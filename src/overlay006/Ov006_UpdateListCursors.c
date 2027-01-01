#include "game/ov006_core.h"

/* One cursor for the buttons and one for the cards. Bit 0x20 of the flags makes a cursor active. */
int Ov006_UpdateListCursors(ListPage *page) {
    Popup *popup = &gOv006_Popup;
    Dialog *dialog = &gOv006_Dialog;
    void *cursor;
    int flags;
    ListView *view = &page->views[page->list];
    ButtonPlace *place;
    int rows;
    int x;
    int y;

    cursor = Script_FindObject(page->script, OBJECT_SPRITE, LIST_SPRITE_BUTTON_CURSOR);
    flags = 0x8c9;
    if (!IsPopupOpen(popup) && !IsDialogOpen(dialog) && page->cursorOnList == 0) {
        flags |= 0x20;
    }
    switch (page->mode) {
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
        place = &gOv006_MenuItemsDeckEdit[page->buttonPlace];
        break;
    case PAGE_TRADE_LIST:
        place = &gOv006_MenuItemsTradeList[page->buttonPlace];
        break;
    default:
        place = &gOv006_MenuItemsOther[page->buttonPlace];
        break;
    }
    ScriptObject_SetValue(cursor, VALUE_X, place->x);
    ScriptObject_SetValue(cursor, VALUE_Y, place->y);
    ScriptObject_SetValue(cursor, VALUE_PRIORITY, 2);
    ScriptObject_SetValue(cursor, VALUE_ORDER, 0);
    ScriptObject_SetValue(cursor, VALUE_SPRITE, place->cursor);
    ScriptObject_SetValue(cursor, VALUE_FLAGS, flags);
    cursor = Script_FindObject(page->script, OBJECT_SPRITE, LIST_SPRITE_CARD_CURSOR);
    rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    y = view->row;
    if (y >= 0 && y < rows) {
        flags = 0x8c9;
        if (!IsPopupOpen(popup) && !IsDialogOpen(dialog) && page->cursorOnList == 1) {
            flags |= 0x20;
        }
    } else {
        flags = 0;
    }
    if (page->list == LIST_RELATED) {
        x = view->column * LIST_CARD_STEP + 14;
        y = y * LIST_ROW_STEP + 86;
    } else {
        x = view->column * LIST_CARD_STEP + 14;
        y = y * LIST_ROW_STEP + 54;
    }
    ScriptObject_SetValue(cursor, VALUE_X, x);
    ScriptObject_SetValue(cursor, VALUE_Y, y);
    ScriptObject_SetValue(cursor, VALUE_PRIORITY, 2);
    ScriptObject_SetValue(cursor, VALUE_ORDER, 0);
    ScriptObject_SetValue(cursor, VALUE_SPRITE, 0);
    ScriptObject_SetValue(cursor, VALUE_FLAGS, flags);
    return 1;
}
