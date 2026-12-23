#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224ab44(int player) {
    unsigned int idx = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount <= idx) return;
    do {
        if (func_0202e234(data_ov002_022cf16c.players[player & 1].grave[idx].id) != 0) {
            func_ov002_02253458(player, 14, idx);
        }
        idx++;
    } while (idx < data_ov002_022cf16c.players[player & 1].graveCount);
}
