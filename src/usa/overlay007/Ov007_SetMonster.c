#include "../game/ov007_core.h"

/* Build the picture path, set the monster values on 3D object 2 in view->card
 * and set the shared new-monster flag. */
int Ov007_SetMonster(EffectView *view, int card) {
    CardMonster *monster;
    void *object;

    sprintf(view->cardPath, gOv007_CardPathFormat, card);
    Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | FLAG_NEW_MONSTER);
    object = Script_FindObject(view->card, OBJECT_3D, 2);
    monster = Ov007_FindMonster(view, card);
    ScriptObject_SetValue(object, 14, monster->index);
    ScriptObject_SetValue(object, 15, monster->palette);
    ScriptObject_SetValue(object, VALUE_X, monster->x);
    ScriptObject_SetValue(object, VALUE_Y, monster->y);
    ScriptObject_SetValue(object, VALUE_Z, monster->z);
    ScriptObject_SetValue(object, 10, monster->scale);
    ScriptObject_SetValue(object, VALUE_LOOK, monster->tail.bytes.sub);
    return 1;
}
