#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_effect_choices.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveReviveSelfThenDestroyTargets(Ov002Effect *self, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
            return 0;
        }
        Ov002_ResolveReviveSelf(self, previous);
        return 0x7f;
    case 0x7f:
        Ov002_ResolveDestroySelectedSlots(self);
        return 0;
    }
    return 0;
}
