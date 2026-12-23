#include "../game/ov002_duel.h"

extern int func_0202e1e0(unsigned int);
extern int func_0202df24(unsigned int, int);
extern int func_ov002_021ca360(int, unsigned int);
extern int func_ov002_021b3ef8(int, int, int, int);
extern void func_ov002_02253370(int, int, int);

void func_ov002_0224bd68(int a, int b, int c) {
    unsigned int i = 0;
    unsigned int side = a & 1;
    unsigned int id;
    Ov002CardWord *p;

    if (data_ov002_022cf08c.players[side].deckCount <= i) {
        return;
    }
    p = data_ov002_022cf08c.players[side].deck;
    do {
        id = p->id;
        if (func_0202e1e0(id) != 0 && func_0202df24(id, c) != 0 && func_ov002_021ca360(a, id) != 0) {
            if (func_ov002_021b3ef8(a, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                func_ov002_02253370(a, 13, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side].deckCount);
}
