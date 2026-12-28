#include "../game/ov002_effect.h"

/* Ov002_ResolveDiscardOrSummonFromHand: tag6 bitfield + if-else 2 helpers (gotcha 7). */

extern int Ov002_ResolveRandomOpponentDiscard(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveSpecialSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveDiscardOrSummonFromHand(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xf) {
        return Ov002_ResolveRandomOpponentDiscard(self, arg);
    }
    return Ov002_ResolveSpecialSummonFromHand(self, arg);
}
