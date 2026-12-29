#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveGreed(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_ResolveLifePointChanges(effect, previous);
    Ov002_QueueRemoveSlotEffect(effect->player, effect->slot, effect->id, 1);
    return 0;
}
