#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202ea5c(int unused0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022502f0(int player) {
    int b0 = player & 1;
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[b0].graveCount > i) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202ea5c(id) != 0 &&
                func_ov002_021ca310(player, id) != 0 && func_ov002_021b9ac0(row) != 0) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            row++;
        } while (i < base->graveCount);
    }
}
