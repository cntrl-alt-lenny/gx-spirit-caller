/* Ov002_CanActivateMonsterRelief: family 3 sibling. */
#include "../game/ov002_chain.h"

extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateMonsterRelief(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CanActivateOnOpposingAttack(self, arg) == 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg) != 0;
}
