#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveSkipOpponentDraw(Ov002Effect *effect) {
    Ov002_QueueSetPlayerFlag(1 - effect->player, 0, 1);
    return 0;
}
