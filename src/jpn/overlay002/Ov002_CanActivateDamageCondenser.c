#include "../game/ov002_effect.h"

/* Ov002_CanActivateDamageCondenser (ov002): only for type6 == 0xf with the +0x14 word's
 * bit 21 equal to the card's side bit: both checks must pass, then report
 * whether that side's deckCount is non-zero. */
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateDamageCondenser(Ov002Effect *self, Ov002Effect *arg1) {
    if (self->event == 0xf) {
        if (self->valueBit21 != self->player)
            return 0;
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
            return 0;
        if (Ov002_CanActivateWithDiscardCost(self, arg1) == 0)
            return 0;
        return gOv002_Duel.players[self->player & 1].deckCount != 0;
    }
    return 0;
}
