#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"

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
