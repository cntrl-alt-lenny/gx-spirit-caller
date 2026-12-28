/* Check for a free summon zone and the once-per-turn limit before testing the other hand card. */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *arg1);
extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *arg1);

int Ov002_CanActivateVampireGenesis(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0)
        return 0;
    return Ov002_CanActivateWithListableOtherHandCard(self, arg1) != 0;
}
