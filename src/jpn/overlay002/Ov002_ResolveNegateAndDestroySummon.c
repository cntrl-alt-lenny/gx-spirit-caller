#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_summon.h"

/* The effect answers a summon, so its value holds the summon event. */
int Ov002_ResolveNegateAndDestroySummon(Ov002Effect *effect) {
    Ov002SummonEvent *summon = &effect->detail.summon;

    if (SLOT(summon->player, summon->slot).card.id != 0) {
        Ov002_DisableSlotCopyAndShowNegation(summon->player, summon->slot, summon->copy);
        Ov002_DestroyNegatedSlot(effect, summon->player, summon->slot);
    }
    return 0;
}
