#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveHalveOpponentLifeRoundedUp(Ov002Effect *self) {
    int v = gOv002_Duel.players[(1 - self->player) & 1].lifePoints;
    Ov002_QueueSetLifePoints(1 - self->player, (v + 1) >> 1);
    return 0;
}
