#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02250350(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        do {
            if (func_0202b878(data_ov002_022cf16c.players[player & 1].grave[i].id) == 0xf)
                func_ov002_02253458(player, 14, i);
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
