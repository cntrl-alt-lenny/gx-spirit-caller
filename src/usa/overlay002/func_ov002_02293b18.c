#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side : 1; } Card;

extern int func_ov002_02259e8c(int x);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern void func_ov002_021c4bbc(int a, int b, int *out);
int func_ov002_02293b18(Card *self) {
    int out[11];
    int limit = 0;
    int i;
    if (func_ov002_02259e8c(self->side) == 0) return 0;
    for (i = 0; i < 5; i++) {
        if (data_ov002_022cf08c.players[self->side & 1].slots[i].card.id != 0 && data_ov002_022cf08c.players[self->side & 1].slots[i].value == 0) {
            limit = limit > func_ov002_021c8390(self->side, i) ? limit : func_ov002_021c8390(self->side, i);
        }
    }
    for (i = 0; i < 5; i++) {
        if (func_ov002_022574e0((int)self, 1 - self->side, i) != 0) {
            func_ov002_021c4bbc(1 - self->side, i, out);
            if (data_ov002_022cf08c.players[(1 - self->side) & 1].slots[i].value == 0) {
                if (out[5] >= limit && out[6] < limit) return 1;
            } else {
                if (out[6] >= limit && out[5] < limit) return 1;
            }
        }
    }
    return 0;
}
