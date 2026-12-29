#include "../game/ov002_effect_steps.h"

int Ov002_ResolveApplyTurnPlayerEffect(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(TURN.turnPlayer, effect->id, 1, 0);
    return 0;
}
