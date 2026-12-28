#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot,
        unsigned short keyOrSource, unsigned short kindAndParameter,
        unsigned short value);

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
