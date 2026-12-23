#include "../game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int func_0202e1e0(int x);
extern int func_02030538(int a);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c37e4(int side, int index);
int func_ov002_02292e2c(Self *self) {
    unsigned int i;
    if (!((data_ov002_022cf08c.players[self->side & 1].slots[11].flags >> 17) & 1)) {
        if (func_ov002_021bc538(self->side) != 0) {
            i = 0;
            if (i < data_ov002_022cf08c.players[self->side & 1].handCount) do {
                unsigned int id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
                if (func_0202e1e0(id) != 0 && func_02030538(id) == 0) {
                    Ov002CardWord *p = &data_ov002_022cf08c.players[self->side & 1].hand[i];
                    if (func_ov002_021c37e4(self->side, p->index * 2 + p->player) >= 7) return 1;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
        }
    }
    return 0;
}
