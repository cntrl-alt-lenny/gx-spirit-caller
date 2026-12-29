#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveSoulTaker(Ov002Effect *effect) {
    int location;

    if (Ov002_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(effect, player, slot) != 0) {
                Ov002_QueueGainLifePoints(1 - effect->player, 1000);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}
