#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224de90(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].graveCount) {
        do {
            if (func_0202b824(data_ov002_022cf08c.players[side & 1].grave[i].id) == 0x16 &&
                func_0202b86c(data_ov002_022cf08c.players[side & 1].grave[i].id) == 4)
                func_ov002_02253370(side, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
    }
}
