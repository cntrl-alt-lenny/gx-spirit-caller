#include "ov002_core.h"

struct Ov002Effect;
extern int Ov002_ResolveDestroySelectedSlots(struct Ov002Effect *effect);
extern int Ov002_ResolveReviveSelf(struct Ov002Effect *effect, struct Ov002Effect *arg);

int Ov002_ResolveReviveSelfThenDestroyTargets(struct Ov002Effect *self, struct Ov002Effect *arg1) {
    int f5a8 = CE288->f_5a8;

    if (f5a8 != 0x7f) {
        if (f5a8 != 0x80)
            goto ret0_only;
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
            return 0;
        Ov002_ResolveReviveSelf(self, arg1);
        return 0x7f;
    }
    Ov002_ResolveDestroySelectedSlots(self);
    return 0;
ret0_only:
    return 0;
}
