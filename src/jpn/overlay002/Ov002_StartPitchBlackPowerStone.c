#include "../game/ov002_effect.h"

/* Ov002_StartPitchBlackPowerStone: run Ov002_StartOfferEffectAndApplyCost; when it is finished, call Ov002_QueueChangeCappedCounters with
 * 3 for the card's own slot, unless the card is in another state. */
typedef unsigned short u16;

extern int Ov002_StartOfferEffectAndApplyCost(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int amount);

int Ov002_StartPitchBlackPowerStone(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_StartOfferEffectAndApplyCost(self, arg1) != 0) {
        if (self->category == 0) Ov002_QueueChangeCappedCounters(self->player, self->slot, 3);
        return 1;
    }
    return 0;
}
