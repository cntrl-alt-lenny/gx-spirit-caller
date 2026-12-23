#include "game/ov002_duel.h"

extern int func_0202de9c(int unused0);
extern int func_0202e234(int x);
extern int func_ov002_021c33e4(int player, int side, int index);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224b3b0(int player) {
    int b0 = player & 1;
    unsigned int i = 0;

    Ov002CardWord *row;
    if (data_ov002_022cf16c.players[b0].graveCount <= i) return;
    row = data_ov002_022cf16c.players[b0].grave;
    do {
        int id = row->id;
        if (func_0202e234(id) != 0 && func_0202de9c(id) == 0 && func_ov002_021c33e4(player, player, i) != 0) {
            func_ov002_02253458(player, 14, i);
        }
        i++;
        row++;
    } while (i < data_ov002_022cf16c.players[b0].graveCount);
}
