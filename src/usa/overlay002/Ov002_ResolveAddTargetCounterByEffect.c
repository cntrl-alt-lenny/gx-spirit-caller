#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveAddTargetCounterByEffect(Ov002Effect *effect) {
    unsigned int target;
    unsigned short location;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        location = (unsigned short)target;
        slot = (location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_QueueChangeCountersByEffect(player, slot, 1, 0x1a90);
        }
    }
    return 0;
}
