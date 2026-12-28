#include "../game/ov002_duel.h"

struct Self {
    u16 f0;
    u16 b0 : 1;
};

int Ov002_FitsSlotBlastHeldByATribute(struct Self *self, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (player == self->b0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    return gOv002_Duel.players[player & 1].slots[idx].value == 0;
}
