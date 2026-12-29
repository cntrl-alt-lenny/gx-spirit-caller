#include "../game/ov002_effect_steps.h"

int Ov002_ResolveStaunchDefender(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_QueueAddSlotEffect(player, slot, effect->id, 2, 0);
            Ov002_QueueAddPlayerEffect(1 - effect->player, effect->id, 1, 0);
        }
    }
    return 0;
}
