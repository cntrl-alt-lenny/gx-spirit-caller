#include "game/ov002_duel.h"

extern int func_0202e234(unsigned int);
extern int func_0202df78(unsigned int, int);
extern int func_ov002_021ca440(int, unsigned int);
extern int func_ov002_021b3fd8(int, int, int, int);
extern void func_ov002_02253458(int, int, int);

void func_ov002_0224be50(int a, int b, int c) {
    unsigned int i = 0;
    unsigned int side = a & 1;
    unsigned int id;
    Ov002CardWord *p;

    if (data_ov002_022cf16c.players[side].deckCount <= i) {
        return;
    }
    p = data_ov002_022cf16c.players[side].deck;
    do {
        id = p->id;
        if (func_0202e234(id) != 0 && func_0202df78(id, c) != 0 && func_ov002_021ca440(a, id) != 0) {
            if (func_ov002_021b3fd8(a, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                func_ov002_02253458(a, 13, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf16c.players[side].deckCount);
}
