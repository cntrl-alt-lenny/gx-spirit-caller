#include "../game/ov002_chain.h"

extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveReturnSelfToDeckAndShuffle(Ov002Effect *self) {
    if (self->effectNegated) {
        return 0;
    }
    Ov002_ReturnSlotToDeck(self, self->player, self->slot);
    Ov002_QueueDeckShuffle(self->copy & 1);
    return 0;
}
