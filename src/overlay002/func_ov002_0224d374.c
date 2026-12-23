#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_ov002_021b9128(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224d374(int player, int unused, int mode) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf16c.players[side].graveCount;
    if (count > idx) {
        int id;
        Ov002CardWord *row = data_ov002_022cf16c.players[side].grave;
        Ov002Player *base = &data_ov002_022cf16c.players[side];
        do {
            id = row->id;
            if (func_0202e234(id) != 0) {
                if (func_ov002_021b9128(id, mode ? 2 : 1) != 0) {
                    func_ov002_02253458(player, 14, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
