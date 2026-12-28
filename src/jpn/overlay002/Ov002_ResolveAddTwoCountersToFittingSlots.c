#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);

int Ov002_ResolveAddTwoCountersToFittingSlots(Ov002Effect *effect) {
    int player, slot;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_QueueChangeCountersByEffect(player, slot, 2, 0x1a90);
            }
        }
    }
    return 0;
}
