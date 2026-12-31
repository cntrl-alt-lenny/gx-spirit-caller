#include "../game/ov002_duel.h"
#include "../game/ov002_leave_field.h"

#include "../game/ov002_effect.h"

int Ov002_ResolveRemoveActiveSelfFromPlay(Ov002Effect *self) {
    unsigned int side = self->player;
    unsigned int idx = self->slot;
    unsigned int val = self->copy;
    Ov002Slot *p = &gOv002_Duel.players[side & 1].slots[idx];
    if (val != p->card.index * 2 + p->card.player) {
        return 0;
    }
    if (gOv002_Duel.players[side & 1].slots[idx].active == 0) {
        return 0;
    }
    Ov002_RemoveOwnSlotFromPlay(side, idx, 0);
    return 0;
}
