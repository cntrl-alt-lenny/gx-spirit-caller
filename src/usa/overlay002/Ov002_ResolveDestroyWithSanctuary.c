#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct hdr { unsigned short pad; unsigned short side : 1; };

extern int Ov002_ResolveDestroyFittingSlots(void *effect, int b);

int Ov002_ResolveDestroyWithSanctuary(struct hdr *p, int q) {
    if (data_ov002_022cf08c.players[p->side & 1].slots[FIELD_SLOT].active == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[p->side & 1].slots[FIELD_SLOT].card.id != 0x175e) {
        return 0;
    }
    return Ov002_ResolveDestroyFittingSlots(p, q);
}
