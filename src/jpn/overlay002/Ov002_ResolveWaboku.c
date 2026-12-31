#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

typedef unsigned short u16;

int Ov002_ResolveWaboku(Ov002Effect *self) {
    if (self->effectNegated) {
        return 0;
    }
    Ov002_QueueSetPlayerFlag(self->player, 0x17, 1);
    return 0;
}
