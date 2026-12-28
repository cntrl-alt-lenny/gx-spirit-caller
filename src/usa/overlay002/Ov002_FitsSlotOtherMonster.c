#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short f2;
    unsigned short a : 6;
    unsigned short key : 9;
} Self;

int Ov002_FitsSlotOtherMonster(Self *self, int player, int idx) {
    if (idx > 4) return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0)
        return 0;
    return self->key != gOv002_Duel.players[player & 1].slots[idx].card.player + (gOv002_Duel.players[player & 1].slots[idx].card.index << 1);
}
