#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short side:1; };
int Ov002_FitsSlotDesertSunlight(struct Self *self, int player, int idx) {
    if (player != self->side) return 0;
    if (idx >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active != 0) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value != 0) return 0;
    }
    return 1;
}
