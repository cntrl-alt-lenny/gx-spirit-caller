#include "game/ov002_effect.h"

/* Ov002_CanActivateOnSummonWithListMinimum: C-39 — if b6_11==6, return (unsigned)helper(bit0,
 * f0, 0) >= bits18-19 of f14; else 0. Body inside the `if` so the
 * b6_11!=6 path branches to the shared return 0 (orig `bne`). */
typedef unsigned short u16;
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateOnSummonWithListMinimum(Ov002Effect *self) {
    if (self->event == 6) {
        return (unsigned int)Ov002_CountListableCards(self->player, self->id, 0) >= self->valueBits18_19;
    }
    return 0;
}
