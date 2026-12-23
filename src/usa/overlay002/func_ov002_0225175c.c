#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202de48(int unused0);
extern int func_0202ea74(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0225175c(int a) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].graveCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->grave;
        do {
            u32 id = p->id;
            if (func_0202e1e0(id) != 0 && func_0202de48(id) == 0 && func_0202ea74(id) != 0 && func_ov002_021c3304(a, a, i) != 0)
                func_ov002_02253370(a, 14, i);
            i++;
            p++;
        } while (i < base->graveCount);
    }
}
