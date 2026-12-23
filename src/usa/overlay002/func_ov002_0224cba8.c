#include "../game/ov002_duel.h"

extern unsigned int func_0202b86c(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224cba8(int player) {
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
        do {
            if (func_0202b86c(data_ov002_022cf08c.players[player & 1].grave[i].id) == 3) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
