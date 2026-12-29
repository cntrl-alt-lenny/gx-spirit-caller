#include "../game/ov002_effect.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveShuffleOwnDeck(Ov002Effect *p) {
    Ov002_QueueDeckShuffle(p->player);
    return 0;
}
