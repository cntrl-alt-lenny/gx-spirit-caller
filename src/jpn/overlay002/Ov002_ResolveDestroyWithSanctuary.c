#include "game/ov002_extra_cards.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDestroyWithSanctuary(Ov002Effect *p, Ov002Effect *q) {
    if (gOv002_Duel.players[p->player & 1].slots[FIELD_SLOT].active == 0) {
        return 0;
    }
    if (gOv002_Duel.players[p->player & 1].slots[FIELD_SLOT].card.id != THE_SANCTUARY_IN_THE_SKY) {
        return 0;
    }
    return Ov002_ResolveDestroyFittingSlots(p, q);
}
