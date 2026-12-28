#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern void Ov002_QueueGainLifePoints(int side, int amount);
int Ov002_ResolveSebeksBlessing(Ov002Effect *self) {
    if (self->effectNegated) return 0;
    Ov002_QueueGainLifePoints(self->player, (u16)self->value);
    return 0;
}
