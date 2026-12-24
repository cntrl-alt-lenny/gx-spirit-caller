/* Ov002_ResolveTheUnhappyMaiden: post a 0x1C event (high bit = self bit0), payload 1. */
#include "ov002_core.h"
int Ov002_ResolveTheUnhappyMaiden(struct Ov002Self *self) {
    Ov002_QueueCommand((u16)((self->b0 ? 0x8000 : 0) | 0x1C), 1, 0, 0);
    return 0;
}
