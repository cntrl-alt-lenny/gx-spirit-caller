#include "../game/ov002_effect.h"

/* Ov002_StartCursedSealOfTheForbiddenSpell: helper(bit0, 1, 0, 1); return 1.
 *
 *   ldrh r0; mov r1, #1; mov r3, r1 (=1); lsl/lsr → bit0; mov r2, #0
 *   bl helper(bit0, 1, 0, 1); mov r0, #1; pop
 */

extern void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartCursedSealOfTheForbiddenSpell(Ov002Effect *self) {
    Ov002_RequestDiscardAsCost(self->player, 1, 0, 1);
    return 1;
}
