#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplyKindTwoToFittingSlots(Ov002Effect *effect) {
    int j;

    for (j = 0; j < 2; j++) {
        int i;
        for (i = 0; i < 5; i++) {
            if (Ov002_EffectStillFitsSlot(effect, j, i) != 0) {
                unsigned short effectId = effect->id;
                Ov002_TryAddSlotEffect(effect, j, i, effectId, 2, 0);
            }
        }
    }
    return 0;
}
