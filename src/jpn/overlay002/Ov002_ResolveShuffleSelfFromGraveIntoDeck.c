#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveShuffleSelfFromGraveIntoDeck(Ov002Effect *effect) {
    if (Ov002_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1)) {
        Ov002_QueueDeckShuffle(effect->player);
    }
    return 0;
}
