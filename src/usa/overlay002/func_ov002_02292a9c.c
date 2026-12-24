#include "../game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int func_0202e1e0(int x);
extern int func_02030538(int a);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bca30(int side, int card, int flag);
extern int func_ov002_021c37e4(int side, int index);
/* The caller supplies a side and tests the result; the existing void/pointer definition loses both facts. */
extern int func_ov002_0227d570(int side, int arg);
int func_ov002_02292a9c(Self *self, int unused1) {
    unsigned int i;
    if (func_ov002_021bca30(1 - self->side, 0, 1) > 0) {
        if (!((data_ov002_022cf08c.players[self->side & 1].slots[11].flags >> 17) & 1)) {
            i = 0;
            if (i < data_ov002_022cf08c.players[self->side & 1].handCount) do {
                unsigned int id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
                if (func_0202e1e0(id) != 0 && func_02030538(id) == 0 && func_ov002_021bc538(self->side) != 0) {
                    Ov002CardWord *p = &data_ov002_022cf08c.players[self->side & 1].hand[i];
                    int n = func_ov002_021c37e4(self->side, p->index * 2 + p->player);
                    if (n >= 7) {
                        if (func_ov002_0227d570(self->side, 1) >= 0) return 1;
                    } else if (n >= 5) return 1;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
        }
    }
    return 0;
}
