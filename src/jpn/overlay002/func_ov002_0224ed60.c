#include "../game/ov002_duel.h"

extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224ed60(int player) {
    unsigned int idx = 0;
    int side = player & 1;
    if (data_ov002_022cf08c.players[side].graveCount > idx) {
        do {
            func_ov002_02253370(player, 14, idx);
            idx++;
        } while (idx < data_ov002_022cf08c.players[side].graveCount);
    }
}
