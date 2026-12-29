#include "../game/script_views.h"
#include "../game/script_objects.h"

int Script_ReleaseEffect(ScriptEffect *effect) {
    if (effect->state.pc == 0) {
        return 0;
    }
    effect->state.pc = 0;
    Script_FreeEffectMotions(effect);
    return 1;
}
