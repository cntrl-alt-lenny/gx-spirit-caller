#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

int Ov002_FitsSlotDesertSunlight(Ov002Effect *self, int player, int idx) {
    if (player != self->player) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active != 0) {
        if (gOv002_Duel.players[player & 1].slots[idx].value != 0) {
            return 0;
        }
    }
    return 1;
}
