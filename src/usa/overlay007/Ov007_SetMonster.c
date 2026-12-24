#include "../game/ov007_core.h"

/* Shows the card of another monster. Likely the scripts load the picture when they see the flag. */
int Ov007_SetMonster(EffectView *view, int card) {
    CardMonster *monster;
    void *object;

    sprintf(view->cardPath, gOv007_CardPathFormat, card);
    func_020221e0(SHARED_FLAGS, func_020221f8(SHARED_FLAGS) | FLAG_NEW_MONSTER);
    object = (void *)func_0202160c(view->card, OBJECT_3D, 2);
    monster = Ov007_FindMonster(view, card);
    func_0202165c(object, 14, monster->index);
    func_0202165c(object, 15, monster->unk4);
    func_0202165c(object, VALUE_X, monster->x);
    func_0202165c(object, VALUE_Y, monster->y);
    func_0202165c(object, VALUE_Z, monster->z);
    func_0202165c(object, 10, monster->unk12);
    func_0202165c(object, VALUE_LOOK, monster->unk17);
    return 1;
}
