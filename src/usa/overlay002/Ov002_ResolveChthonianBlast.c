#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveChthonianBlast(Ov002Effect *effect, Ov002Effect *previous) {
    int result;
    if (EFFECTS.resolveResult != 0x78) {
        return Ov002_ResolveDestroyByExtremeStat(effect, previous);
    }
    Ov002_BeginEventGroup();
    Ov002_DestroySlots(effect, EFFECTS.targetIndex);
    Ov002_DealEffectDamage(effect, 1 - effect->player, (unsigned)effect->targets[0] >> 1);
    result = Ov002_DealEffectDamage(effect, effect->player,
            (unsigned)effect->targets[0] >> 1);
    Ov002_EndEventGroup();
    return 0;
}
