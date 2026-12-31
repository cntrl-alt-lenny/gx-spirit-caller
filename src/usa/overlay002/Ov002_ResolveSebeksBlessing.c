#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

typedef unsigned short u16;
int Ov002_ResolveSebeksBlessing(Ov002Effect *self) {
    if (self->effectNegated) {
        return 0;
    }
    Ov002_QueueGainLifePoints(self->player, (u16)self->value);
    return 0;
}
