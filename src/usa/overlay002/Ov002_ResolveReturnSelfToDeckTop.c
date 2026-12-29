#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveReturnSelfToDeckTop(Ov002Effect *effect) {
    Ov002_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1);
    return 0;
}
