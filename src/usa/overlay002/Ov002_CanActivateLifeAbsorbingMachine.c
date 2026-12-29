#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

int Ov002_CanActivateLifeAbsorbingMachine(Card *self) {
    return Ov002_SlotHasCurrentTurnEffect(self->player, PLAYER_EFFECTS, LIFE_ABSORBING_MACHINE);
}
