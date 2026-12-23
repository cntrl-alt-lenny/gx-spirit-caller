#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224eab4(int player) {
    unsigned int i;
    Ov002CardWord *c;

    i = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount <= i)
        return;
    c = data_ov002_022cf16c.players[player & 1].grave;
    do {
        if (func_0202b878(c->id) == 0xb)
            func_ov002_02253458(player, 0xe, i);
        i++;
        c++;
    } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
}
