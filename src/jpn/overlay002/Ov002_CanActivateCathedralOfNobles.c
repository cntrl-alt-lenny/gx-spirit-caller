#include "../game/ov002_effect.h"

/* Ov002_CanActivateCathedralOfNobles: eq-check early + helper2(bit0, fld5) tail.
 *
 *     bl helper1(bit0); cmp #0; moveq #0; popeq
 *     ldrh r0; lsl r1, r0, #26; lsl r2, r0, #31; lsr r0, r2, #31; lsr r1, r1, #27
 *     bl helper2(bit0, fld5); cmp #0; movne #1; moveq #0; pop
 *
 * Multi-bitfield: bit0 (bit 0) + fld5 (5 bits starting at bit 1).
 */

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanSlotGoToGrave(int player, int index);

int Ov002_CanActivateCathedralOfNobles(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    return Ov002_CanSlotGoToGrave(self->player, self->slot) != 0;
}
