#include "../game/ov002_effect_steps.h"

extern void Ov002_TributeOwnSlot(int player, int slot);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);

/* The tribute is only queued, so the counter can still be read. The effect summons that many
 * tokens. */
int Ov002_StartTributeSelfAndReadCounter(Ov002Effect *effect) {
    Ov002_TributeOwnSlot(effect->player, effect->slot);
    effect->targets[0] = Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot);
    return 1;
}
