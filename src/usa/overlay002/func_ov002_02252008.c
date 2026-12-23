#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202ed3c(int a0);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02252008(int player, int excluded) {
    unsigned int i;
    Ov002CardWord *row;
    unsigned int count = data_ov002_022cf08c.players[player & 1].graveCount;
    i = 0;
    if (i < count) {
        row = data_ov002_022cf08c.players[player & 1].grave;
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202ed3c(id) != 0 && id != excluded && func_ov002_021c3304(player, player, i) != 0) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            row++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
