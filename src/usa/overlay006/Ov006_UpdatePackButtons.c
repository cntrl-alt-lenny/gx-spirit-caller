#include "../game/ov006_tables.h"

#define THUMB_WAY 70                /* pixels */

int Ov006_UpdatePackButtons(PackPage *page) {
    ListPlace *place = &page->places[page->place];
    void *object;
    int i;
    int picture;
    int x;
    int y;
    MenuButton *button = gOv006_PackPageButtons;
    int flags;

    for (i = 0; i < PACK_BUTTONS; button++, i++) {
        object = Script_FindObject(page->list, OBJECT_SPRITE, i);
        flags = 0;
        if (i != PACK_BUTTON_SCROLL_BAR && (place->scrolls || i < PACK_BUTTON_SCROLL_BAR
            || i > PACK_BUTTON_SCROLL_THUMB || i == PACK_BUTTON_SCROLL_BAR)) {
            if (Ov006_HasMorePackText(&gOv006_PackInfo) || i != PACK_BUTTON_MORE_TEXT) {
                flags = 0x1c1;
            }
        }
        if (i == page->button) {
            picture = button->pressedPicture;
        } else if (place->scrolls) {
            int action = gOv005_ScrollBar.action;

            if ((action == SCROLL_THUMB && i == PACK_BUTTON_SCROLL_THUMB)
                || (action == SCROLL_BACK_ONE && i == PACK_BUTTON_SCROLL_BACK)
                || (action == SCROLL_ON_ONE && i == PACK_BUTTON_SCROLL_ON)) {
                picture = button->pressedPicture;
            } else {
                picture = button->picture;
            }
        } else {
            picture = button->picture;
        }
        x = button->x;
        y = button->y;
        if (place->scrolls && i == PACK_BUTTON_SCROLL_THUMB) {
            y += place->first * THUMB_WAY / (place->count - PACK_ROWS);
        }
        ScriptObject_SetValue(object, VALUE_PICTURE, i);
        ScriptObject_SetValue(object, VALUE_X, x);
        ScriptObject_SetValue(object, VALUE_Y, y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, button->priority);
        ScriptObject_SetValue(object, VALUE_ORDER, button->order);
        ScriptObject_SetValue(object, VALUE_SET, button->set);
        ScriptObject_SetValue(object, VALUE_SPRITE, picture);
        ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    }
    return 1;
}
