#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveMagicReflector(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot(effect, 0);
        int player = packed & 0xff;
        int slot = ((unsigned short)packed >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_QueueChangeCountersByEffect(player, slot, 1, effect->id);
        }
    }
    return 0;
}
