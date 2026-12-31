#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateCombinationAttack(Ov002Effect *self, Ov002Effect *arg) {
    if (gOv002_Duel.phase != 3) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg);
}
