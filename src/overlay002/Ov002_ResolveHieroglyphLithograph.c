#include "game/ov002_effect.h"
#include "game/ov002_slot_effects.h"

/* Puts a player effect of kind 5 on the player. */
int Ov002_ResolveHieroglyphLithograph(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 5, 0);
    return 0;
}
