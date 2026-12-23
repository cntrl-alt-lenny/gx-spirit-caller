#include "game/ov002_duel.h"

extern int func_ov002_021b3fd8(int a, int b, int c, int d);
extern void func_ov002_02253458(int a, int b, int c);

void func_ov002_02248fdc(int arg0) {
    unsigned int i = 0;
    Ov002CardWord *p;

    if (data_ov002_022cf16c.players[arg0 & 1].deckCount <= i)
        return;
    p = data_ov002_022cf16c.players[arg0 & 1].deck;
    do {
        if (p->id == 0x12a1) {
            if (func_ov002_021b3fd8(arg0, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                func_ov002_02253458(arg0, 13, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf16c.players[arg0 & 1].deckCount);
}
