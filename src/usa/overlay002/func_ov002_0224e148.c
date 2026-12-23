#include "../game/ov002_duel.h"

extern int func_0202f994(int x);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224e148(int player) {
    int i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
        do {
            if (func_0202f994(data_ov002_022cf08c.players[player & 1].grave[i].id) == 1)
                func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
