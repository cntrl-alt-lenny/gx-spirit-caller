#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int Ov002_FindInExtraDeckById(int, int);
extern int func_ov002_0226f3ec(int player, int val);

int func_ov002_02259900(int player, int arg1) {
    int idx;
    Ov002CardWord *e;

    idx = Ov002_FindInExtraDeckById(player, arg1);
    if (idx < 0) {
        return 0;
    }
    e = &data_ov002_022cf08c.players[player & 1].extra[idx];
    return func_ov002_0226f3ec(player, e->index * 2 + e->player);
}
