#include "../game/ov006_core.h"

/* Object 0 is the model of a monster. Object 1 is shown for spells and traps. */
int Ov006_UpdateModel(ModelView *view) {
    void *object;
    CardMonster *monster;
    int flags;
    int id;

    object = (void *)Script_FindObject(view->script, OBJECT_3D, 0);
    monster = Ov006_FindCardModel(view, view->card);
    if (monster && view->timer >= 15) {
        ScriptObject_SetValue(object, 15, monster->index);
        ScriptObject_SetValue(object, 16, monster->unk4);
        ScriptObject_SetValue(object, 14, monster->unk17);
        ScriptObject_SetValue(object, 10, monster->unk12);
        ScriptObject_SetValue(object, VALUE_X, view->isSecondView ? monster->secondX : monster->x);
        ScriptObject_SetValue(object, VALUE_Y, view->isSecondView ? monster->secondY : monster->y);
        ScriptObject_SetValue(object, VALUE_Z, view->isSecondView ? monster->secondZ : monster->z);
        id = monster->id;
        flags = 0x41;
        if (id != view->shownModel) {
            flags |= 0x200;
        }
        if (view->viewChanged) {
            view->viewChanged = 0;
            flags |= 0x400;
        }
        if (view->isSecondView) {
            flags |= 4;
        }
        view->shownModel = id;
    } else {
        flags = 0;
        view->shownModel = -1;
    }
    ScriptObject_SetValue(object, VALUE_FLAGS, flags);

    object = (void *)Script_FindObject(view->script, OBJECT_3D, 1);
    flags = 0;
    if (!monster && view->timer >= 15 && view->card != 0) {
        int frame = Card_GetFrame(view->card);

        if (frame == FRAME_SPELL || frame == FRAME_TRAP) {
            flags |= OBJECT_SHOWN;
        }
    }
    ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    view->timer++;
    return 1;
}
