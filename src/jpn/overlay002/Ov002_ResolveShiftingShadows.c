#include "../game/ov002_effect.h"

/* Shuffles the five monster zones of the player; 31 is one bit for each zone. */

extern void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask);

int Ov002_ResolveShiftingShadows(Ov002Effect *self) {
    Ov002_QueueShuffleMonsterSlots(self->player, 31);
    return 0;
}
