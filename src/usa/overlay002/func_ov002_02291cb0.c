#include "../game/ov002_duel.h"

struct F_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct F_Self {
    unsigned short f0;
    struct F_F2 f2;
};

extern int func_ov002_021b3dec(int a, int b, int c);
extern int func_ov002_02280a64(int a, int b, int c, int d, int e);
extern int func_ov002_021c8390(int a, int b);

int func_ov002_02291cb0(struct F_Self *self) {
    int i;
    int limit;
    if (func_ov002_021b3dec(1 - self->f2.bit0, 11, 0x12ce) == 0) {
        limit = func_ov002_02280a64(self->f2.bit0, self->f2.bit0, -1, 1, 0);
        for (i = 0; i < 5; i++) {
            int p = 1 - self->f2.bit0;
            if (data_ov002_022cf08c.players[p & 1].slots[i].card.id != 0 && data_ov002_022cf08c.players[p & 1].slots[i].value == 0) {
                if (func_ov002_021c8390(p, i) < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
