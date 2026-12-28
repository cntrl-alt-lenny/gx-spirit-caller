#include "game/ov002_effect.h"

/* Ov002_CanActivateSpellOfPain: C-39 — like 0228ad20 but return (helper(arg1) &
 * 2) > 0. */
typedef unsigned short u16;
extern int Ov002_GetEffectDamageSides(Ov002Effect *effect);
int Ov002_CanActivateSpellOfPain(Ov002Effect *self, Ov002Effect *arg1) {
    if (arg1 == 0) return 0;
    if (arg1->player == self->player) return 0;
    return (Ov002_GetEffectDamageSides(arg1) & 2) > 0;
}
