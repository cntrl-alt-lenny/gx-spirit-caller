#include "../game/ov002_chain.h"

extern int Ov002_CanActivateWithDistinctChainIds(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateMiraculousRebirth(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.current + 1 < 4) {
        return 0;
    }
    if (Ov002_CanActivateWithDistinctChainIds(effect, previous) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
