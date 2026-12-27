#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short flag : 1;
    unsigned short rest : 15;
} Self;

int Ov002_FitsSlotOpposingSetDefenceMonster(Self *self, int a1, int a2) {
    unsigned int cnt = data_ov002_022cf08c.players[a1 & 1].slots[a2].card.id;

    if (a1 != 1 - self->flag) {
        return 0;
    }
    if (a2 >= 5) {
        return 0;
    }
    if (cnt == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].active != 0) {
        return 0;
    }
    return data_ov002_022cf08c.players[a1 & 1].slots[a2].value != 0;
}
