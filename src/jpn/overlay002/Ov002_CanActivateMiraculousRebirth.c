#include "../game/ov002_effect.h"

extern char gOv002_Chain[];
extern int Ov002_CanActivateWithDistinctChainIds(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateMiraculousRebirth(Ov002Effect *a, Ov002Effect *b) {
    if (*(int *)(gOv002_Chain + 0x484) + 1 < 4) return 0;
    if (Ov002_CanActivateWithDistinctChainIds(a, b) == 0) return 0;
    return Ov002_CanActivateSpecialSummonFromList(a, b);
}
