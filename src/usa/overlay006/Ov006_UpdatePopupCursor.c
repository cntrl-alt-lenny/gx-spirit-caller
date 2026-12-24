#include "../game/ov006_core.h"

int Ov006_UpdatePopupCursor(Popup *popup) {
    void *object = Script_FindObject(popup->script, OBJECT_SPRITE, 0);

    ScriptObject_SetValue(object, VALUE_X, popup->x + 9 + popup->column * ITEM_SIZE);
    ScriptObject_SetValue(object, VALUE_Y, popup->y + 9 + popup->row * ITEM_SIZE);
    ScriptObject_SetValue(object, VALUE_PRIORITY, 0);
    ScriptObject_SetValue(object, VALUE_ORDER, 0);
    ScriptObject_SetValue(object, VALUE_FLAGS, 0xe9);
    return 1;
}
