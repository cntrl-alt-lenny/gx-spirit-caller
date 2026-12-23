#include "../game/ov002_duel.h"

extern int func_0202ea74(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224f73c(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            if (func_0202ea74(data_ov002_022cf08c.players[player & 1].grave[i].id) != 0)
                func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
