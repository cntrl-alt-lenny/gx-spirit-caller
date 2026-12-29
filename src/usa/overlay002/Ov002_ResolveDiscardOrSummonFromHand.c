#include "../game/ov002_effect.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveDiscardOrSummonFromHand(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xf) {
        return Ov002_ResolveRandomOpponentDiscard(self, arg);
    }
    return Ov002_ResolveSpecialSummonFromHand(self, arg);
}
