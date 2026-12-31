#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveClayCharge(Ov002Effect *card) {
    unsigned int flags = gOv002_Duel.flags;
    int mask = 0;
    int result;
    if (flags & 1) {
        return 0;
    }
    flags >>= 1;
    if (!(flags & 1)) {
        return 0;
    }
    Ov002_BeginEventGroup();
    mask |= 1 << (gOv002_Battle.slot + (gOv002_Battle.player << 4));
    mask |= 1 << (gOv002_Battle.otherSlot + (gOv002_Battle.other << 4));
    Ov002_DestroySlots(card, mask);
    result = Ov002_DealEffectDamage(card, 1 - card->player, 0x320);
    Ov002_EndEventGroup();
    return 0;
}
