#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int index);

void func_ov002_021b1da0(int a0, int a1) {
    int i, j;
    unsigned int key;
    unsigned int index, next;
    Ov002Node *e;
    i = 0;
    key = (unsigned char)a0 | ((unsigned char)a1 << 8);
    do {
        for (j = 0; j <= 11; j++) {
            index = data_ov002_022cf08c.players[i & 1].slots[j].chain;
            while (index != 0) {
                e = &data_ov002_022cf08c.nodes[index];
                next = e->next;
                if (e->kind >= 6 && e->pair == (u16)key)
                    func_ov002_021b1ca4(index);
                index = next;
            }
        }
        i++;
    } while (i < 2);
}
