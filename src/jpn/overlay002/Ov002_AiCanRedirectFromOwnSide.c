#include "../game/ov002_ai.h"
#include "../game/ov002_choose_targets.h"

int Ov002_AiCanRedirectFromOwnSide(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (effect->player != (Ov002_GetTargetSlot((void *)previous, 0) & 0xff)) {
        return 0;
    }
    int i;

    for (i = 0; i <= FIELD_SLOT; i++) {
        if (Ov002_IsAlternateEffectTarget(previous, 1 - effect->player, i) != 0) {
            return 1;
        }
    }
    return 0;
}
