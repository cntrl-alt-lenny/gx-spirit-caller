#include "game/ov002_effect.h"
#include "game/ov002_queue.h"

int Ov002_ResolveLifeEqualizer(Ov002Effect *effect) {
    Ov002_QueueSetLifePoints(effect->player, 3000);
    Ov002_QueueSetLifePoints(1 - effect->player, 3000);
    return 0;
}
