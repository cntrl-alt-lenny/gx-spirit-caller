#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;
int Ov002_CanActivateGatherYourMind(Ov002Effect *self) {
    int v = (int)gOv002_Duel.players[self->player & 1].deckCount;
    if (v != 0) {
        return Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) == 0;
    }
    return 0;
}
