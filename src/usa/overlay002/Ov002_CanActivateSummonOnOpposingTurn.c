/* Ov002_CanActivateSummonOnOpposingTurn: 0 when the active player (d008c+3308) already owns this
 * self's flag; else query Ov002_CanActivateSpecialSummonWithFreeZone (arg1 passed through). */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateSummonOnOpposingTurn(Ov002Effect *self, Ov002Effect *arg1) {
    if (*(int *)(data_ov002_022d008c + 3308) == self->player) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
