#include "../game/ov006_core.h"

/* Two sprites: the cursor and a frame around the row, it seems. */
int Ov006_UpdateRecipeCursor(RecipePage *page) {
    int kind = page->kind;
    ListPlace *places = page->places;
    void *object;
    int flags;
    int i;
    int key;
    int y;
    int picture;
    int x;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            key = 33;
        } else {
            key = 8;
        }
        object = Script_FindObject(page->list, OBJECT_SPRITE, key);
        if (page->ready != 0 && places[kind].row >= 0 && places[kind].row < RECIPE_ROWS) {
            if (i == 0) {
                flags = 0x1c9;
                if (!IsDialogOpen(&gOv006_Dialog)) {
                    flags |= 0x20;
                }
            } else {
                flags = 0x1c1;
            }
        } else {
            flags = 0;
        }
        if (i == 0) {
            picture = 0;
            x = 11;
            y = places[kind].row * RECIPE_ROW_HEIGHT + 27;
        } else {
            picture = 19;
            x = 15;
            y = places[kind].row * RECIPE_ROW_HEIGHT + 30;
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
