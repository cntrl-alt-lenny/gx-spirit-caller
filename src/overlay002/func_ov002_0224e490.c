#include "game/ov002_duel.h"

extern int func_0202de9c(int unused0);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e490(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf16c.players[side & 1].graveCount) {
        do {
            if (func_0202de9c(data_ov002_022cf16c.players[side & 1].grave[i].id) == 0)
                func_ov002_02253458(side, 14, i);
            i++;
        } while (i < data_ov002_022cf16c.players[side & 1].graveCount);
    }
}
