/* Ov002_CanActivateMonsterRelief: family 3 sibling. */
#include "../game/ov002_chain.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateMonsterRelief(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CanActivateOnOpposingAttack(self, arg) == 0) {
        return 0;
    }
    return Ov002_CanActivateSummonFromHandList(self, arg) != 0;
}
