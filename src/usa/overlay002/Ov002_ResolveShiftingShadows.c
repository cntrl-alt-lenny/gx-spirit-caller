#include "../game/ov002_effect.h"
#include "../game/ov002_queue_moves.h"

/* Shuffles the five monster zones of the player; 31 is one bit for each zone. */

int Ov002_ResolveShiftingShadows(Ov002Effect *self) {
    Ov002_QueueShuffleMonsterSlots(self->player, 31);
    return 0;
}
