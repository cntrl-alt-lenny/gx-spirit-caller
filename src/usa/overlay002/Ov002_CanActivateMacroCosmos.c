#include "../game/ov002_chain.h"

extern int Ov002_CanActivateSummonWithZoneAndDeckOrList(Ov002Effect *effect, Ov002Effect *context);

/* Returns 2 when the Special Summon can be offered. Otherwise only category 0 can activate. */
int Ov002_CanActivateMacroCosmos(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSummonWithZoneAndDeckOrList(effect, context) != 0) {
        return 2;
    }
    return effect->category == 0;
}
