#include "../game/ov002_duel.h"

extern int func_ov002_021b3dec(int a, int b, int c);
extern int func_ov002_021e2fc4(unsigned int a, unsigned int b, int c);

int func_ov002_02267144(unsigned int a, int b) {
    unsigned int i;
    Ov002CardWord *e;
    unsigned int key;
    Ov002Player *row;
    if (func_ov002_021b3dec(a, 0xb, b) == 0) {
        i = 0;
        if (data_ov002_022cf08c.players[a & 1].graveCount > i) {
            row = &data_ov002_022cf08c.players[a & 1];
            e = row->grave;
            key = ((a << 31) & 0x80000000) | 0x4e0000 | 0x4000000;
            a = i;
            do {
                if (e->id == b && e->used == 0) {
                    if (func_ov002_021e2fc4(key | (unsigned short)e->id, (unsigned short)(e->index * 2 + e->player), a) != 0) {
                        return 0;
                    }
                }
                i++;
                e++;
            } while (i < row->graveCount);
        }
    }
    return 1;
}
