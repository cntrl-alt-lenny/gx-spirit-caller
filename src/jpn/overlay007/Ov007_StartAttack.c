#include "../game/ov007_core.h"

/* Does nothing while another attack runs. */
int Ov007_StartAttack(EffectView *view, int attack, int size, int position, int isReflected) {
    if (view->effect != 0) {
        return 1;
    }
    view->effect = Script_Open(gOv007_Attacks[attack].script);
    Script_Start(view->effect);
    Script_SetCloseCallback(view->effect, Ov007_OnAttackEnd, &view->effect);
    Ov007_SetUpEffect(view, view->effect, (u16)((size & 0xff) | ((u8)position << 8)));
    view->attack = attack;
    view->size = size;
    view->isReflected = isReflected;
    view->frame = 0;
    return 1;
}
