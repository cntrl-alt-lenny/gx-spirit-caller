#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveMarkFittingMonsterSlots(Ov002Effect *effect) {
    int outer, inner;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner <= 4; inner++) {
            if (Ov002_EffectStillFitsSlot(effect, outer, inner) != 0) {
                Ov002_TryAddSlotEffect(effect, outer, inner, effect->id, 3, 0);
            }
        }
    }
    return 0;
}
