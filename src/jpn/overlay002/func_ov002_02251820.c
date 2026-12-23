#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202de48(int unused0);
extern int func_0202ea74(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251820(int a) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            u32 id = p->id;
            if (func_0202e1e0(id) != 0 && func_0202de48(id) == 0 && func_0202ea74(id) != 0 && func_ov002_021ca360(a, id) != 0)
                func_ov002_02253370(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
