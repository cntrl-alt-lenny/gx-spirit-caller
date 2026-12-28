#include "../game/ov002_effect.h"

/* Ov002_CanActivateSpatialCollapse: helper(!bit0)>5 early + helper(bit0)<=5 tail.
 *
 *     bl helper(1-bit0); cmp r0, #5; movgt #0; popgt
 *     bl helper(bit0); cmp r0, #5; movle #1; movgt #0; pop
 *
 * if (helper(1-bit0) > 5) return 0; return helper(bit0) <= 5;
 */

extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CanActivateSpatialCollapse(Ov002Effect *self) {
    if (Ov002_CountFieldCardsIncludingBattle(1 - self->player) > 5) return 0;
    return Ov002_CountFieldCardsIncludingBattle(self->player) <= 5;
}
