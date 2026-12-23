#include "game/ov002_duel.h"

extern int func_0202e234(int a);
extern int func_ov002_021b9128(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224d0f8(int player) {
    unsigned int i = 0;
    Ov002CardWord *p;
    int side = player & 1;
    if (data_ov002_022cf16c.players[side].graveCount > i) {
        p = data_ov002_022cf16c.players[side].grave;
        do {
            int id = p->id;
            if (func_0202e234(id) != 0 && func_ov002_021b9128(id, 1) != 0)
                func_ov002_02253458(player, 14, i);
            i++;
            p++;
        } while (i < data_ov002_022cf16c.players[side].graveCount);
    }
}
