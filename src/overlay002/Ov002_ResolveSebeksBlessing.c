#include "game/ov002_effect.h"

/* Ov002_ResolveSebeksBlessing: C-39 — guard on bit 2 of +4; else
 * Ov002_QueueGainLifePoints(bit0@2, (u16)f14); return 0. */
typedef unsigned short u16;
extern void Ov002_QueueGainLifePoints(int side, int amount);
int Ov002_ResolveSebeksBlessing(Ov002Effect *self) {
    if (self->effectNegated) return 0;
    Ov002_QueueGainLifePoints(self->player, (u16)self->value);
    return 0;
}
