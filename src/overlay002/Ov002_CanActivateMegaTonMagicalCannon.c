#include "game/ov002_effect.h"

/* Ov002_CanActivateMegaTonMagicalCannon: C-39b tag-check early-return + cross-call compare.
 *
 *   if (self->event == 0x23) return 1;
 *   int n = helper(self->player);
 *   return n >= helper2(self);
 *
 * Orig (72 B, 18 ARM insns): tag6 early-return via `cmp; moveq #1;
 * ldmeqia` predicated pop; then bit0 helper, helper2 cross-call compare.
 */

extern int Ov002_CountSpellCountersOf(int bit);
extern int Ov002_GetSpellCounterCost(Ov002Effect *p);

int Ov002_CanActivateMegaTonMagicalCannon(Ov002Effect *self) {
    int n;
    if (self->event == 0x23) return 1;
    n = Ov002_CountSpellCountersOf(self->player);
    return n >= Ov002_GetSpellCounterCost(self);
}
