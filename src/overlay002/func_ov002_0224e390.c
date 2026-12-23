#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202b950(int x);
extern int func_0202b878(int x);
extern int func_ov002_021ca440(int a, int b);
extern int func_ov002_021b3fd8(int a, int b, int c, int d);
extern void func_ov002_02253458(int a, int b, int c);

void func_ov002_0224e390(int a, int b) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *s;

    if (i < data_ov002_022cf16c.players[a & 1].deckCount) {
        s = &data_ov002_022cf16c.players[a & 1];
        p = s->deck;
        do {
            id = p->id;
            if (func_0202e234(id) != 0 && func_0202b950(id) <= 0x5dc
                && func_0202b878(id) == func_0202b878(b)
                && func_ov002_021ca440(a, id) != 0
                && func_ov002_021b3fd8(a, 0xb, 0x12a1, p->index * 2 + p->player) == 0) {
                func_ov002_02253458(a, 0xd, i);
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
}
