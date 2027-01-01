#include "game/ov002_effect.h"
#include "game/ov002_slot_effects.h"

/* Puts a player effect of kind 5 on the other player. */
int Ov002_ResolveFrozenSoul(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, 0);
    return 0;
}
