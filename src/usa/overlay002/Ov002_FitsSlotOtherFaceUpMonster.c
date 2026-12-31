#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

int Ov002_FitsSlotOtherFaceUpMonster(Ov002Effect *self, int player, int idx) {
    if (idx > 4) {
        return 0;
    }
    player &= 1;
    if (gOv002_Duel.players[player].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player].slots[idx].active == 0) {
        return 0;
    }
    {
        return self->copy != gOv002_Duel.players[player].slots[idx].card.index * 2 + gOv002_Duel.players[player].slots[idx].card.player;
    }
}
