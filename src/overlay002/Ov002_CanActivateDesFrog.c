/* Ov002_CanActivateDesFrog: guard on func_ov002_021ff3bc(self); if
 * cf17c[player]==0, run func_ov002_0223f6c4/Ov002_CountListableCards and bail if that
 * fails; finally return Ov002_CountInGrave(player, 0x1919) != 0. */
#include "ov002_core.h"

extern int func_ov002_0223f6c4(struct Ov002Self *self);
extern int Ov002_CountListableCards(int player, int f0, int result);
extern int Ov002_CountInGrave(int player, unsigned int k);

int Ov002_CanActivateDesFrog(struct Ov002Self *self, int arg1) {
    if (func_ov002_021ff3bc(self, arg1) == 0)
        return 0;
    if (*(int *)((char *)data_ov002_022cf17c + (self->b0 & 1) * 0x868) == 0) {
        int result = func_ov002_0223f6c4(self);
        if (Ov002_CountListableCards(self->b0, self->f0, result) == 0)
            return 0;
    }
    if (Ov002_CountInGrave(self->b0, 0x1919) == 0)
        return 0;
    return 1;
}
