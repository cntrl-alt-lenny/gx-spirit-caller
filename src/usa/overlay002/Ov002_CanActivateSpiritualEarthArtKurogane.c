#include "../game/ov002_effect.h"

/* Ov002_CanActivateSpiritualEarthArtKurogane: eq-check early + helper(bit0, f0, 0) != 0 tail.
 *
 *     bl helper1(bit0); cmp #0; moveq #0; popeq
 *     ldrh r1, [r4]; mov r2, #0; ldrh r0; lsl/lsr → bit0
 *     bl helper2(bit0, f0, 0); cmp #0; movne #1; moveq #0; pop
 */

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateSpiritualEarthArtKurogane(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    return Ov002_CountListableCards(self->player, self->id, 0) != 0;
}
