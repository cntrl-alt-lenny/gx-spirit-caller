#include "../game/ov006_core.h"

#define ITEM_SPRITES 35

/* The icons of the items; those that cannot be chosen look different. */
int Ov006_UpdatePopupItems(Popup *popup) {
    int flags;
    int i;
    int x;
    int y;
    int item;
    int column;
    int row;
    int columns;
    void *object;

    for (i = 0; i < ITEM_SPRITES; i++) {
        columns = popup->columns;
        if (i < columns * popup->rows) {
            column = i % columns;
            row = i / columns;
            x = popup->x + 9 + column * ITEM_SIZE;
            y = popup->y + 9 + row * ITEM_SIZE;
            item = Ov006_GetPopupItem(popup, column, row);
            if (item >= 0) {
                flags = 0x8c1;
                switch (popup->menu) {
                case MENU_JUMP_FRAME:
                case MENU_JUMP_LEVEL:
                case MENU_JUMP_ATTRIBUTE:
                case MENU_JUMP_TYPE:
                case MENU_JUMP_ICON:
                case MENU_JUMP_LIMIT:
                case MENU_JUMP_NEW:
                    if (popup->starts[i] < 0) {
                        flags |= OBJECT_OFF;
                    }
                    break;
                }
                if (popup->disabled[i / 32] & (1 << (i % 32))) {
                    flags |= OBJECT_OFF;
                }
            } else {
                item = 0;
                flags = 0;
            }
        } else {
            x = 0;
            y = 0;
            flags = 0;
        }
        object = Script_FindObject(popup->script, OBJECT_SPRITE, i + 1);
        ScriptObject_SetValue(object, VALUE_PICTURE, i);
        ScriptObject_SetValue(object, VALUE_X, x);
        ScriptObject_SetValue(object, VALUE_Y, y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, 1);
        ScriptObject_SetValue(object, VALUE_ORDER, 1);
        ScriptObject_SetValue(object, VALUE_SET, 0);
        ScriptObject_SetValue(object, VALUE_SPRITE, item);
        ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    }
    return 1;
}
