#include "../game/ov002_effect.h"

extern int Ov002_CanActivateWithFaceUpDragon(Ov002Effect *self);

int Ov002_CanActivateDragonsGunfire(Ov002Effect *effect, Ov002Effect *previous) {
    return Ov002_CanActivateWithFaceUpDragon(effect) ? 2 : 0;
}
