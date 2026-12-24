#include "../game/ov006_core.h"

/* The sign for the wireless link, in the corner of the screen. */
int Ov006_UpdateSignalStrength(RecipePage *page) {
    void *object;
    int flags;
    int set;
    int strength;

    object = Script_FindObject(page->frame, OBJECT_SPRITE, 0);
    if (Link_GetKind()) {
        flags = 0x8c1;
        set = (Link_GetKind() != 1) ? 1 : 0;
        strength = Link_GetSignalStrength();
    } else {
        flags = 0;
        set = flags;
        strength = flags;
    }
    ScriptObject_SetValue(object, VALUE_X, 248);
    ScriptObject_SetValue(object, VALUE_Y, 8);
    ScriptObject_SetValue(object, VALUE_PRIORITY, 0);
    ScriptObject_SetValue(object, VALUE_ORDER, 0);
    ScriptObject_SetValue(object, VALUE_SET, set);
    ScriptObject_SetValue(object, VALUE_SPRITE, strength);
    ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    return 1;
}
