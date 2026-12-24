#include "../game/ov007_core.h"

/* Shows the card of another monster. Likely the scripts load the picture when they see the flag. */
int Ov007_SetMonster(EffectView *view, int card) {
    CardMonster *monster;
    void *object;

    sprintf(view->cardPath, gOv007_CardPathFormat, card);
    Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | FLAG_NEW_MONSTER);
    object = (void *)Script_FindObject(view->card, OBJECT_3D, 2);
    monster = Ov007_FindMonster(view, card);
    ScriptObject_SetValue(object, 14, monster->index);
    ScriptObject_SetValue(object, 15, monster->unk4);
    ScriptObject_SetValue(object, VALUE_X, monster->x);
    ScriptObject_SetValue(object, VALUE_Y, monster->y);
    ScriptObject_SetValue(object, VALUE_Z, monster->z);
    ScriptObject_SetValue(object, 10, monster->unk12);
    ScriptObject_SetValue(object, VALUE_LOOK, monster->unk17);
    return 1;
}
