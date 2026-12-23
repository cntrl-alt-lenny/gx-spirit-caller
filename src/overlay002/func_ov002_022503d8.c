#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202eab0(int unused0);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_021b9ba0(Ov002CardWord *p);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_022503d8(int player) {
    int b0 = player & 1;
    unsigned int i = 0;
    if (data_ov002_022cf16c.players[b0].graveCount > i) {
        Ov002CardWord *row = data_ov002_022cf16c.players[b0].grave;
        Ov002Player *base = &data_ov002_022cf16c.players[b0];
        do {
            int id = row->id;
            if (func_0202e234(id) != 0 && func_0202eab0(id) != 0 &&
                func_ov002_021ca3f0(player, id) != 0 && func_ov002_021b9ba0(row) != 0) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            row++;
        } while (i < base->graveCount);
    }
}
