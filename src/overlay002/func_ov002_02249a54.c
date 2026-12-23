#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_02253458(int a, int b, int c);

void func_ov002_02249a54(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i)
        return;
    do {
        if (func_0202b878(data_ov002_022cf16c.players[player & 1].deck[i].id) == 0x16 &&
            func_0202b8c0(data_ov002_022cf16c.players[player & 1].deck[i].id) == 6)
            func_ov002_02253458(player, 0xd, i);
        i++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
