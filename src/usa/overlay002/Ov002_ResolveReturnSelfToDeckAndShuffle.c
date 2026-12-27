#include "ov002_core.h"

struct Obj {
    u16 pad0;
    u16 a : 1;
    u16 b : 5;
    u16 rest : 10;
    u16 c : 2;
    u16 d : 1;
    u16 e : 3;
    u16 g : 9;
};

int Ov002_ResolveReturnSelfToDeckAndShuffle(struct Obj *self)
{
    if (self->d) {
        return 0;
    }
    Ov002_ReturnSlotToDeck((int)self, self->a, self->b);
    Ov002_QueueDeckShuffle(self->g & 1);
    return 0;
}
