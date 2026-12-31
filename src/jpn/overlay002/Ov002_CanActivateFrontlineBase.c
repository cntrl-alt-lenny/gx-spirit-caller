#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateFrontlineBase(Ov002Effect *self, Ov002Effect *arg) {
    int n = Ov002_CanActivateOncePerTurn(self, arg);
    if (n == 0) {
        return 0;
    }
    return Ov002_CanActivateSummonFromHandList(self, arg);
}
