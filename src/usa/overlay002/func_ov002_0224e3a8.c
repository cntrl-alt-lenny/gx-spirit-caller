#include "../game/ov002_duel.h"

extern int func_0202de48(int unused0);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224e3a8(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].graveCount) {
        do {
            if (func_0202de48(data_ov002_022cf08c.players[side & 1].grave[i].id) == 0)
                func_ov002_02253370(side, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
    }
}
