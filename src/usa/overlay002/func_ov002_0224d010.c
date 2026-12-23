#include "../game/ov002_duel.h"

extern int func_0202e1e0(int a);
extern int func_ov002_021b9048(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224d010(int player) {
    unsigned int i = 0;
    Ov002CardWord *p;
    int side = player & 1;
    if (data_ov002_022cf08c.players[side].graveCount > i) {
        p = data_ov002_022cf08c.players[side].grave;
        do {
            int id = p->id;
            if (func_0202e1e0(id) != 0 && func_ov002_021b9048(id, 1) != 0)
                func_ov002_02253370(player, 14, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[side].graveCount);
    }
}
