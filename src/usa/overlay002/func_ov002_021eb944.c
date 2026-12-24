#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short f2;
    unsigned short a : 6;
    unsigned short key : 9;
} Self;

extern int Ov002_IsTrapMonster(int a0, int a1);
int func_ov002_021eb944(Self *self, int player, int idx) {
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0)
            return 0;
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    return self->key != data_ov002_022cf08c.players[player & 1].slots[idx].card.player + (data_ov002_022cf08c.players[player & 1].slots[idx].card.index << 1);
}
