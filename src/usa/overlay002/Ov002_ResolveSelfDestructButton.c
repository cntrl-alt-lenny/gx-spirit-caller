#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveSelfDestructButton(Ov002Effect *self) {
    Ov002_QueueSetLifePoints(self->player, 0);
    Ov002_QueueSetLifePoints(1 - self->player, 0);
    return 0;
}
