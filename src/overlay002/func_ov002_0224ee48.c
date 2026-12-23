#include "game/ov002_duel.h"

extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224ee48(int player) {
    unsigned int idx = 0;
    int side = player & 1;
    if (data_ov002_022cf16c.players[side].graveCount > idx) {
        do {
            func_ov002_02253458(player, 14, idx);
            idx++;
        } while (idx < data_ov002_022cf16c.players[side].graveCount);
    }
}
