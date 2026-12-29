#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_request.h"

/* The player discards one card, but only if the target was destroyed. */
int Ov002_ResolveDarkWorldLightning(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_TryDestroyFirstTarget(effect) != 0) {
            return 0x7f;
        }
        break;
    case 0x7f:
        Ov002_RequestDiscard(effect->player, 1, 0, 0);
        break;
    }
    return 0;
}
