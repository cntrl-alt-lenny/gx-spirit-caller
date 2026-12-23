#include "../game/ov002_duel.h"

extern int func_0202ea74(int id);
extern void func_ov002_02253370(int a, int b, int c);
void func_ov002_022516d8(int a) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            if (func_0202ea74(p->id) != 0)
                func_ov002_02253370(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
