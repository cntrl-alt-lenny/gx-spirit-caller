#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_ov002_02253370(int a, int b, int c);

void func_ov002_0224996c(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i)
        return;
    do {
        if (func_0202b824(data_ov002_022cf08c.players[player & 1].deck[i].id) == 0x16 &&
            func_0202b86c(data_ov002_022cf08c.players[player & 1].deck[i].id) == 6)
            func_ov002_02253370(player, 0xd, i);
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
