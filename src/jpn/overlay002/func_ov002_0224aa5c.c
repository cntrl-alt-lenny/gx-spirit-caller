#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224aa5c(int player) {
    unsigned int idx = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= idx) return;
    do {
        if (func_0202e1e0(data_ov002_022cf08c.players[player & 1].grave[idx].id) != 0) {
            func_ov002_02253370(player, 14, idx);
        }
        idx++;
    } while (idx < data_ov002_022cf08c.players[player & 1].graveCount);
}
