#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveReturnSelfToDeckAndShuffle(Ov002Effect *self) {
    if (self->effectNegated) {
        return 0;
    }
    Ov002_ReturnSlotToDeck(self, self->player, self->slot);
    Ov002_QueueDeckShuffle(self->copy & 1);
    return 0;
}
