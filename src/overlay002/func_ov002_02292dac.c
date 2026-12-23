#include "game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int func_0202e234(int x);
extern int func_0203058c(int a);
extern int func_ov002_021bc618(int arg0);
extern int func_ov002_02292da4(void);
extern int func_ov002_0228d544(int side, int (*predicate)(void), int flag, int mode);
extern int func_ov002_021c38c4(int side, int index);
/* The caller supplies a side and tests the result; the existing void/pointer definition loses both facts. */
extern int func_ov002_0227d660(int side, int arg);
int func_ov002_02292dac(Self *self) {
    int excluded;
    int i;

        if (!((data_ov002_022cf16c.players[self->side & 1].slots[11].flags >> 17) & 1)) {
            excluded = func_ov002_0228d544(self->side, func_ov002_02292da4, 1, 1);
            if (excluded < 0) return 0;
            i = 0;
            if (i < data_ov002_022cf16c.players[self->side & 1].handCount) do {
                int id = data_ov002_022cf16c.players[self->side & 1].hand[i].id;
                if (i != excluded && func_0202e234(id) != 0 && func_0203058c(id) == 0 && func_ov002_021bc618(self->side) != 0) {
                    Ov002CardWord *p = &data_ov002_022cf16c.players[self->side & 1].hand[i];
                    int n = func_ov002_021c38c4(self->side, p->index * 2 + p->player);
                    if (n >= 7) {
                        if (func_ov002_0227d660(self->side, 1) >= 0) return 1;
                    } else if (n >= 5) return 1;
                }
                i++;
            } while (i < data_ov002_022cf16c.players[self->side & 1].handCount);
        }
    return 0;
}
