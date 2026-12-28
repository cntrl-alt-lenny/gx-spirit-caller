#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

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
