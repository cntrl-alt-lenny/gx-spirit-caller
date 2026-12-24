#include "../game/ov007_core.h"

extern const u32 data_020d0e10[];   /* the script of the reflection */

/* Plays the sounds; a reflection starts with the fourth frame. */
int Ov007_UpdateAttack(EffectView *view) {
    Script *reflection;

    if (view->effect != 0) {
        if (Ov007_IsSoundFrame(view) != 0) {
            PLAY_SOUND(Ov007_GetAttackSound(view, view->attack, view->size));
        }
        if (view->frame == 3 && view->isReflected != 0) {
            reflection = func_02021174(data_020d0e10);
            func_02021428(reflection);
            Ov007_SetUpEffect(view, reflection, 0);
        } else if (view->frame == 10 && view->isReflected == 0) {
            func_020221e0(SHARED_FLAGS, func_020221f8(SHARED_FLAGS) | FLAG_NOT_REFLECTED);
        }
        view->frame++;
    } else {
        view->frame = 0;
    }
    return 1;
}
