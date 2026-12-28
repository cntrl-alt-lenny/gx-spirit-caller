#include "../game/script_objects.h"

extern int Script_FreeEffectMotions(ScriptEffect *);

int Script_ReleaseEffect(ScriptEffect *effect) {
    if (effect->state.pc == 0) {
        return 0;
    }
    effect->state.pc = 0;
    Script_FreeEffectMotions(effect);
    return 1;
}
