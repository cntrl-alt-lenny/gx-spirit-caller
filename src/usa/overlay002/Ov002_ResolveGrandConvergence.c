#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_target_monster.h"

int Ov002_ResolveGrandConvergence(Ov002Effect *effect) {
    Ov002_BeginEventGroup();
    Ov002_DealEffectDamage(effect, 1 - effect->player, 300);
    Ov002_DestroySlots(effect,
            Ov002_GetSlotMaskWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyAllMonsters));
    Ov002_EndEventGroup();
    return 0;
}
