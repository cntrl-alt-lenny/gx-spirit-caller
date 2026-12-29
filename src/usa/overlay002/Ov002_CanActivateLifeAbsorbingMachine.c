#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;

/* Checks for the card's current-turn effect in player effect slot 11. */
int Ov002_CanActivateLifeAbsorbingMachine(Ov002Effect *self) {
    return Ov002_SlotHasCurrentTurnEffect(self->player, PLAYER_EFFECTS, LIFE_ABSORBING_MACHINE);
}
