#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202b950(int x);
extern int func_0202e5ac(int x);
extern int func_ov002_021ca440(int a, int b);
extern int func_ov002_021b3fd8(int a, int b, int c, int d);
extern void func_ov002_02253458(int a, int b, int c);

void func_ov002_0224bf3c(int arg0) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *s;

    if (i < data_ov002_022cf16c.players[arg0 & 1].deckCount) {
        s = &data_ov002_022cf16c.players[arg0 & 1];
        p = s->deck;
        do {
            id = p->id;
            if (func_0202e234(id) != 0 && func_0202b950(id) <= 0x5dc &&
                func_0202e5ac(id) != 0 && func_ov002_021ca440(arg0, id) != 0) {
                if (func_ov002_021b3fd8(arg0, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                    func_ov002_02253458(arg0, 13, i);
                }
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
}
