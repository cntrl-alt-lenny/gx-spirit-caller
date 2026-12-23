#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224b1f8(int player, int unused, int kind) {
    int i = 0;
    int b0 = player & 1;
    int id;
    Ov002CardWord *row;
    if (data_ov002_022cf08c.players[b0].graveCount <= i) return;
    row = data_ov002_022cf08c.players[b0].grave;
    do {
        id = row->id;
        if (func_0202b824(id) == 17 && func_ov002_021c3304(player, player, i) != 0) {
            if (kind == ((int)func_0202b854(id) >= 6 ? 6 : (int)func_0202b854(id))) {
                func_ov002_02253370(player, 14, i);
            }
        }
        i++;
        row++;
    } while (i < data_ov002_022cf08c.players[b0].graveCount);
}
