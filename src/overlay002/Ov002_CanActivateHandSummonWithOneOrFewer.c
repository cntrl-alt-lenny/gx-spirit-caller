#include "game/ov002_effect.h"

/* Ov002_CanActivateHandSummonWithOneOrFewer: C-39 — guard on bits 18-19 of the int at +0x14,
 * then helper1(bit0) <= 1, then tail helper2(self, arg). */
typedef unsigned short u16;
extern int Ov002_CountMonsters(int player);
extern int Ov002_CanActivateWithHandAndSummonPermission(Ov002Effect *effect,
        Ov002Effect *unusedContext);
int Ov002_CanActivateHandSummonWithOneOrFewer(Ov002Effect *self, Ov002Effect *arg) {
    if (self->valueBits18_19 != 0) return 0;
    if (Ov002_CountMonsters(self->player) > 1) return 0;
    return Ov002_CanActivateWithHandAndSummonPermission(self, arg);
}
