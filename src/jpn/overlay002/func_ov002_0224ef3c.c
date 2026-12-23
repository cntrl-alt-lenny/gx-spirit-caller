#include "../game/ov002_duel.h"

extern int func_0202e274(int unused0);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224ef3c(int player) {
    int i;
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) return;
    do {
        if (func_0202e274(data_ov002_022cf08c.players[player & 1].grave[i].id) != 0 &&
            func_ov002_021c3304(player, player, i) != 0) {
            func_ov002_02253370(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
