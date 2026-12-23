#include "game/ov002_duel.h"

extern int func_0202ed90(int a0);
extern unsigned int func_0202b8a8(int id);
extern void func_ov002_02253458(int a, int b, int c);
void func_ov002_02251b14(int a, int unused, u32 limit) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf16c.players[player].deckCount) {
        base = &data_ov002_022cf16c.players[(u32)player];
        p = base->deck;
        do {
            u32 id = p->id;
            if (func_0202ed90(id) != 0 && func_0202b8a8(id) <= limit)
                func_ov002_02253458(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
