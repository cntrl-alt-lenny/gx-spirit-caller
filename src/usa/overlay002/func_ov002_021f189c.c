#include "../game/ov002_duel.h"

int func_ov002_021f189c(int a, int b, int c)
{
    Ov002Slot *e = data_ov002_022cf08c.players[b & 1].slots;

    if (e[c].card.id == 0) {
        return 0;
    }
    return data_ov002_022cf08c.players[b & 1].slots[c].active == 0;
}
