#include "game/ov002_effect.h"

/* Ov002_CanActivateSelfTributeWithTwoCounters: C-39b 2-bitfield helper + early-return + tail-call.
 *
 * Sibling shape of Ov002_AiUsesMiracleJurassicEgg with different helpers and cmp threshold.
 */

extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_CanActivateTributeSelfToSpecialSummon(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateSelfTributeWithTwoCounters(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_GetSlotCounterBelowLimit(self->player, self->slot) < 2) return 0;
    return Ov002_CanActivateTributeSelfToSpecialSummon(self, arg1);
}
