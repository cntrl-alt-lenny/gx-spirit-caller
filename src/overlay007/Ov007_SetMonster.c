#include "game/ov007_core.h"

/* Shows the card of another monster. Likely the scripts load the picture when they see the flag. */
int Ov007_SetMonster(EffectView *view, int card) {
    CardMonster *monster;
    void *object;

    sprintf(view->cardPath, gOv007_CardPathFormat, card);
    func_02022234(SHARED_FLAGS, func_0202224c(SHARED_FLAGS) | FLAG_NEW_MONSTER);
    object = (void *)func_02021660(view->card, OBJECT_3D, 2);
    monster = Ov007_FindMonster(view, card);
    func_020216b0(object, 14, monster->index);
    func_020216b0(object, 15, monster->unk4);
    func_020216b0(object, VALUE_X, monster->x);
    func_020216b0(object, VALUE_Y, monster->y);
    func_020216b0(object, VALUE_Z, monster->z);
    func_020216b0(object, 10, monster->unk12);
    func_020216b0(object, VALUE_LOOK, monster->unk17);
    return 1;
}
