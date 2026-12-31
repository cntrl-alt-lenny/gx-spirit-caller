/* Return 2 when two friendly slots and one opposing slot qualify, otherwise zero. */

#include "../game/ov002_effect.h"

int Ov002_CanActivateTwoProngedAttack(Ov002Effect *self) {
    int n = Ov002_CountFittingSlotsOf(self, self->player);
    if (n < 2) {
        return 0;
    }
    {
        int m = Ov002_CountFittingSlotsOf(self, 1 - self->player);
        return m < 1 ? 0 : 2;
    }
}
