#include "../game/ov007_core.h"

extern const u32 gAttackReflectionScript[];   /* the script of the reflection */

/* Plays the sounds; a reflection starts with the fourth frame. */
int Ov007_UpdateAttack(EffectView *view) {
    Script *reflection;

    if (view->effect != 0) {
        if (Ov007_IsSoundFrame(view) != 0) {
            PLAY_SOUND(Ov007_GetAttackSound(view, view->attack, view->size));
        }
        if (view->frame == 3 && view->isReflected != 0) {
            reflection = Script_Open(gAttackReflectionScript);
            Script_Start(reflection);
            Ov007_SetUpEffect(view, reflection, 0);
        } else if (view->frame == 10 && view->isReflected == 0) {
            Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | FLAG_NOT_REFLECTED);
        }
        view->frame++;
    } else {
        view->frame = 0;
    }
    return 1;
}
