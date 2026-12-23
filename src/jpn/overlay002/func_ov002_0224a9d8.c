#include "../game/ov002_duel.h"

extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224a9d8(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            if (data_ov002_022cf08c.players[player & 1].grave[i].unk15 == 2)
                func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
