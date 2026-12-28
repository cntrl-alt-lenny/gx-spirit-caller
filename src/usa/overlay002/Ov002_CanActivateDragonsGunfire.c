#include "../game/ov002_effect.h"

extern int Ov002_CanActivateWithFaceUpDragon(Ov002Effect *self);
int Ov002_CanActivateDragonsGunfire(Ov002Effect *arg0, Ov002Effect *unused1) {
    return Ov002_CanActivateWithFaceUpDragon(arg0) ? 2 : 0;
}
