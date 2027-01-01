#include "game/ov002_effect.h"
#include "game/ov002_slot_effects.h"

/* Marks the use with a player effect of kind 1. */
int Ov002_StartGatherYourMind(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 1;
}
