#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanActivateWithDeckOrListEntry(Ov002Effect *, Ov002Effect *previous);

int Ov002_CanActivateSummonFromDeckOrList(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDeckOrListEntry(effect, previous);
}
