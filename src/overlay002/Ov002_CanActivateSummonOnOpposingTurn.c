/* Ov002_CanActivateSummonOnOpposingTurn: 0 when the active player (d016c+3308) already owns this
 * self's flag; else query Ov002_CanActivateSpecialSummonWithFreeZone (arg1 passed through). */
#include "ov002_core.h"
int Ov002_CanActivateSummonOnOpposingTurn(struct Ov002Self *self, int arg1) {
    if (*(int *)(data_ov002_022d016c + 3308) == self->b0) return 0;
    return ((int (*)(struct Ov002Self *, int))Ov002_CanActivateSpecialSummonWithFreeZone)(self, arg1);
}
