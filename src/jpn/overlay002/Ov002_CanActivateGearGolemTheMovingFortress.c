#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateGearGolemTheMovingFortress(Ov002Effect *self, Ov002Effect *arg) {
    if (gOv002_Duel.phase != 2) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(self, arg);
}
