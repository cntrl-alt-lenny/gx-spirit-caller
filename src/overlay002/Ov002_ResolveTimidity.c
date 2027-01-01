#include "game/ov002_effect.h"
#include "game/ov002_slot_effects.h"

/* A player effect of kind 1 that counts down from 1. It always stands on player 0's side. */
int Ov002_ResolveTimidity(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(0, effect->id, (1 << 4) | 1, 0);
    return 0;
}
