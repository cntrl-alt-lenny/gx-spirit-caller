/* Check for a free summon zone and the once-per-turn limit before testing the other hand card. */
#include "ov002_core.h"

extern int Ov002_CanActivateOncePerTurn(struct Ov002Self *effect, int arg1);
extern int Ov002_CanActivateWithListableOtherHandCard(struct Ov002Self *effect, int arg1);

int Ov002_CanActivateVampireGenesis(struct Ov002Self *self, int arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0)
        return 0;
    return Ov002_CanActivateWithListableOtherHandCard(self, arg1) != 0;
}
