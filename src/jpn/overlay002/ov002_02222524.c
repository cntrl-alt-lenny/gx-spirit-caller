#include "../game/ov002_queue_moves.h"

struct Ov002Effect;
int Ov002_ResolveExchangeOfTheSpirit(struct Ov002Effect *x) {
    Ov002_QueueSwapDecksAndGraves();
    return 0;
}
