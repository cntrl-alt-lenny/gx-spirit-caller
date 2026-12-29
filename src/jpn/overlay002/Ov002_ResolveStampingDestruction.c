#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveStampingDestruction(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        u32 target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(effect, player, slot) != 0) {
                Ov002_DealEffectDamage(effect,player, 500);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}
