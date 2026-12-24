#include "game/ov007_core.h"

/* Does nothing while another attack runs. */
int Ov007_StartAttack(EffectView *view, int attack, int size, int position, int isReflected) {
    if (view->effect != 0) {
        return 1;
    }
    view->effect = func_020211c8(gOv007_Attacks[attack].script);
    func_0202147c(view->effect);
    func_02021650(view->effect, Ov007_OnAttackEnd, &view->effect);
    Ov007_SetUpEffect(view, view->effect, (u16)((size & 0xff) | ((u8)position << 8)));
    view->attack = attack;
    view->size = size;
    view->isReflected = isReflected;
    view->frame = 0;
    return 1;
}
