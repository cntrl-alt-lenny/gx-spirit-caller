#include "../game/ov002_effect.h"

/* Ov002_CanActivateJudgmentOfPharaoh: helper(bit0, lit1) ne early + helper(bit0, lit2) != 0.
 *
 *     bl helper(bit0, 0x167a); cmp #0; movne #1; popne (early-return 1 if true)
 *     bl helper(bit0, 0x167b); cmp #0; movne #1; moveq #0; pop
 *
 * Pool literals: 0x167a = 5754, 0x167b = 5755.
 */

extern int Ov002_CountInGrave(int side, unsigned int id);

int Ov002_CanActivateJudgmentOfPharaoh(Ov002Effect *self) {
    if (Ov002_CountInGrave(self->player, 0x167a) != 0) return 1;
    return Ov002_CountInGrave(self->player, 0x167b) != 0;
}
