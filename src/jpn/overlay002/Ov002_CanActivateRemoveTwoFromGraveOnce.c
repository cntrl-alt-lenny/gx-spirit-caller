#include "../game/ov002_effect.h"

/* Ov002_CanActivateRemoveTwoFromGraveOnce: 2 null-checks + bool tail (E5 chain).
 *
 * Orig (0x60):
 *   bl helper1(self); cmp #0; moveq #0; popeq
 *   ldrh; bit0; mov r1, r0; bl helper2(bit0, bit0); cmp #0; moveq #0; popeq
 *   ldrh; ldrh f0; mov r2, #0; bit0; bl helper3(bit0, f0, 0)
 *   cmp #2; movge #1; movlt #0; pop
 */

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateRemoveTwoFromGraveOnce(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0) return 0;
    if (Ov002_CanRemoveFromGrave(self->player, self->player) == 0) return 0;
    return Ov002_CountListableCards(self->player, self->id, 0) >= 2;
}
