#include "game/ov002_duel.h"

extern int func_0202f9e8(int x);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e230(int player) {
    int i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].graveCount) {
        do {
            if (func_0202f9e8(data_ov002_022cf16c.players[player & 1].grave[i].id) == 1)
                func_ov002_02253458(player, 14, i);
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
