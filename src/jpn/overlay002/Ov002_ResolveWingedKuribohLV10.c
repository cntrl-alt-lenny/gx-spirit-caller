#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ResolveWingedKuribohLV10(Ov002Effect *effect) {
    int i, j;
    int total = 0;
    int mask;
    Ov002_BeginEventGroup();
    mask = Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (mask & (1 << (j + i * 16))) {
                total += Ov002_GetSlotBaseAttack(i, j);
            }
        }
    }
    Ov002_DealEffectDamage(effect,1 - effect->player, total);
    Ov002_EndEventGroup();
    return 0;
}
