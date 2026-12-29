#include "game/ov002_extra_cards.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveMarkPlayerAndCheckSanctuary(Ov002Effect *self, Ov002Effect *previous) {
    Ov002_QueueAddPlayerEffect(self->player, self->id, 1, 0);
    if (!self->effectNegated) {
        if (gOv002_Duel.players[self->player & 1].slots[FIELD_SLOT].faceUp == 0) {
            return 0;
        }
        if (gOv002_Duel.players[self->player & 1].slots[FIELD_SLOT].card.id !=
                THE_SANCTUARY_IN_THE_SKY) {
            return 0;
        }
        return Ov002_ResolveLifePointChanges(self, previous);
    }
    return 0;
}
