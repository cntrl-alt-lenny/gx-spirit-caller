#include "../game/ov002_duel.h"

extern int func_0202de48(int unused0);
extern int func_0202e1e0(int x);
extern int func_ov002_021c3304(int player, int side, int index);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224b2c8(int player) {
    int b0 = player & 1;
    unsigned int i = 0;

    Ov002CardWord *row;
    if (data_ov002_022cf08c.players[b0].graveCount <= i) return;
    row = data_ov002_022cf08c.players[b0].grave;
    do {
        int id = row->id;
        if (func_0202e1e0(id) != 0 && func_0202de48(id) == 0 && func_ov002_021c3304(player, player, i) != 0) {
            func_ov002_02253370(player, 14, i);
        }
        i++;
        row++;
    } while (i < data_ov002_022cf08c.players[b0].graveCount);
}
