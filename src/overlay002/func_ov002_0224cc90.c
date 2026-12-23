#include "game/ov002_duel.h"

extern unsigned int func_0202b8c0(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224cc90(int player) {
    unsigned int i = 0;

    if (i < data_ov002_022cf16c.players[player & 1].graveCount) {
        do {
            if (func_0202b8c0(data_ov002_022cf16c.players[player & 1].grave[i].id) == 3) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
