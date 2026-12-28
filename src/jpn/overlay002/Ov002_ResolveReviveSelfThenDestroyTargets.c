#include "../game/ov002_chain.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_ResolveDestroySelectedSlots(Ov002Effect *effect);
extern int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveReviveSelfThenDestroyTargets(Ov002Effect *self, Ov002Effect *previous) {
    int step = EFFECTS.resolveResult;

    if (step != 0x7f) {
        if (step != 0x80) {
            goto ret0_only;
        }
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
            return 0;
        }
        Ov002_ResolveReviveSelf(self, previous);
        return 0x7f;
    }
    Ov002_ResolveDestroySelectedSlots(self);
    return 0;
ret0_only:
    return 0;
}
