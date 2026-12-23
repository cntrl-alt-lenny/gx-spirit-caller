#include "game/ov002_duel.h"

extern int func_0202e2c8(int unused0);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224f024(int player) {
    int i;
    i = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount <= i) return;
    do {
        if (func_0202e2c8(data_ov002_022cf16c.players[player & 1].grave[i].id) != 0 &&
            func_ov002_021c33e4(player, player, i) != 0) {
            func_ov002_02253458(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
}
