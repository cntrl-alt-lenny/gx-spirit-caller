#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202ed90(int a0);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_022520f0(int player, int excluded) {
    unsigned int i;
    Ov002CardWord *row;
    unsigned int count = data_ov002_022cf16c.players[player & 1].graveCount;
    i = 0;
    if (i < count) {
        row = data_ov002_022cf16c.players[player & 1].grave;
        do {
            int id = row->id;
            if (func_0202e234(id) != 0 && func_0202ed90(id) != 0 && id != excluded && func_ov002_021c33e4(player, player, i) != 0) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
