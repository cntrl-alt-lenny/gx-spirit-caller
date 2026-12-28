#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveDestroyWithSanctuary(Ov002Effect *p, Ov002Effect *q) {
    if (gOv002_Duel.players[p->player & 1].slots[FIELD_SLOT].active == 0) {
        return 0;
    }
    if (gOv002_Duel.players[p->player & 1].slots[FIELD_SLOT].card.id != 0x175e) {
        return 0;
    }
    return Ov002_ResolveDestroyFittingSlots(p, q);
}
