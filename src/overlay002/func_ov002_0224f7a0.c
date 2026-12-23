#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224f7a0(int player) {
    unsigned int i;

    i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i)
        return;
    do {
        if (func_0202b878(data_ov002_022cf16c.players[player & 1].deck[i].id) == 6) {
            func_ov002_02253458(player, 13, i);
        }
        i++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
