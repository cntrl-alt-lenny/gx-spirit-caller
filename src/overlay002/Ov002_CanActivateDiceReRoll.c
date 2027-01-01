#include "game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "game/ov002_slot_effects.h"

/* Not while this card's effect of kind 2 is already on the player. */
int Ov002_CanActivateDiceReRoll(Ov002Effect *effect) {
    return Ov002_SlotHasEffectKind(effect->player, PLAYER_EFFECTS, effect->id, 2) == 0;
}
