#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveBlastHeldByATribute(Ov002Effect *effect) {
    int mask;

    Ov002_BeginEventGroup();
    mask = Ov002_GetFittingSlots(effect);
    if (Ov002_DestroySlots(effect, mask) != 0) {
        Ov002_DealEffectDamage(effect, 1 - effect->player, 1000);
    }
    Ov002_EndEventGroup();
    return 0;
}
