#include "../game/ov006_core.h"

/* Two sprites on the chosen row. */
int Ov006_UpdatePackCursor(PackPage *page) {
    ListPlace *places;
    int current;
    void *object;
    int flags;
    int i;
    int key;
    int picture;
    int x;
    int y;

    current = page->place;
    places = page->places;
    for (i = 0; i < 2; i++) {
        key = (i == 0) ? 32 : 7;
        object = Script_FindObject(page->list, OBJECT_SPRITE, key);
        if (page->ready != 0 && places[current].row >= 0 && places[current].row < PACK_ROWS) {
            if (i == 0) {
                flags = 0x1c1 + 0x28;
            } else {
                flags = 0x1c1;
            }
        } else {
            flags = 0;
        }
        if (i == 0) {
            picture = 1;
            x = 8;
            y = places[current].row * PACK_ROW_HEIGHT + 30;
        } else {
            picture = 12;
            x = 12;
            y = places[current].row * PACK_ROW_HEIGHT + 33;
        }
        ScriptObject_SetValue(object, VALUE_PICTURE, key);
        ScriptObject_SetValue(object, VALUE_X, x);
        ScriptObject_SetValue(object, VALUE_Y, y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, 3);
        ScriptObject_SetValue(object, VALUE_ORDER, 0);
        ScriptObject_SetValue(object, VALUE_SET, 0);
        ScriptObject_SetValue(object, VALUE_SPRITE, picture);
        ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    }
    return 1;
}
