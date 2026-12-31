#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotBlindDestruction(Ov002Effect *self, int player, int idx) {
    int n;
    if (idx >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (self->targets[0] != 0) {
        n = Ov002_GetSlotLevel(player, idx);
        if (n > 6) {
            n = 6;
        }
        return self->targets[0] == n;
    }
    return 1;
}
