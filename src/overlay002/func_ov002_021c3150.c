#include "game/ov002_duel.h"

extern int func_ov002_021b91f8(int *a, int *b);
extern int func_ov002_021c30bc(u32 a, u32 i);

int func_ov002_021c3150(int player, int *card)
{
    u32 i = 0;

    if (i < data_ov002_022cf16c.players[player & 1].removedCount) {
        Ov002CardWord *c;
        c = data_ov002_022cf16c.players[player & 1].removed;
        do {
            if (func_ov002_021b91f8((int *)c, card))
                return func_ov002_021c30bc(player, i);
            i++;
            c++;
        } while (i < data_ov002_022cf16c.players[player & 1].removedCount);
    }
    return 0;
}
