#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"


void Ov002_RefreshMovedTargetSlot(Ov002Effect *self, int index) {
    Ov002PackedTarget *p;
    unsigned n;
    Ov002CardWord *info;
    int side, i;
    if (index < 5) {
        p = &self->packedTargets[index];
    } else {
        p = &gOv002_ExtraTargets.packed[(self->targetBase + index - 5) % 128];
    }
    n = p->slot;
    if (n > 10) {
        return;
    }
    info = &gOv002_Duel.players[p->player & 1].slots[n].card;
    if (p->copy == info->index * 2 + info->player) {
        return;
    }
    for (side = 0; side < 2; side++) {
        for (i = 0; i <= 10; i++) {
            info = &gOv002_Duel.players[side & 1].slots[i].card;
            if (p->copy == info->index * 2 + info->player) {
                p->player = (u16)side;
                p->slot = (u16)i;
                return;
            }
        }
    }
}
