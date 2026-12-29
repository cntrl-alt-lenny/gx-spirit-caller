#include "../game/ov002_effect_steps.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_leave_field.h"

/* The tribute is only queued, so the counter can still be read. The effect summons that many
 * tokens. */
int Ov002_StartTributeSelfAndReadCounter(Ov002Effect *effect) {
    Ov002_TributeOwnSlot(effect->player, effect->slot);
    effect->targets[0] = Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot);
    return 1;
}
