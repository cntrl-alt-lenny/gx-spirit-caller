#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateDragonsGunfire(Ov002Effect *effect, Ov002Effect *previous) {
    return Ov002_CanActivateWithFaceUpDragon(effect) ? 2 : 0;
}
