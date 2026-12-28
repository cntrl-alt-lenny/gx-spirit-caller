#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct hdr { unsigned short pad; unsigned short side : 1; };

struct Ov002Effect;
extern int Ov002_ResolveDestroyFittingSlots(void *effect, void *b);

int Ov002_ResolveDestroyWithSanctuary(struct hdr *p, struct Ov002Effect *q) {
    if (gOv002_Duel.players[p->side & 1].slots[FIELD_SLOT].active == 0) {
        return 0;
    }
    if (gOv002_Duel.players[p->side & 1].slots[FIELD_SLOT].card.id != 0x175e) {
        return 0;
    }
    return Ov002_ResolveDestroyFittingSlots(p, q);
}
