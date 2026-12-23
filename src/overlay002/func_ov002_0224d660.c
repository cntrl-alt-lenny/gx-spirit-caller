#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202b950(int unused0);
extern int func_ov002_021b9128(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224d660(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf16c.players[side].graveCount;
    if (count > idx) {
        int id;
        Ov002CardWord *row = data_ov002_022cf16c.players[side].grave;
        Ov002Player *base = &data_ov002_022cf16c.players[side];
        do {
            id = row->id;
            if (func_0202e234(id) != 0 && func_0202b950(id) <= 0x5dc && func_ov002_021b9128(id, 3) != 0) {
                func_ov002_02253458(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
