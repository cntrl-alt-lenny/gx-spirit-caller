#include "../game/ov002_effect.h"

extern int Ov002_StartOfferEffectAndApplyCost(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);

int Ov002_StartPitchBlackPowerStone(Ov002Effect *self, Ov002Effect *previous) {
    if (Ov002_StartOfferEffectAndApplyCost(self, previous) != 0) {
        if (self->category == 0) {
            Ov002_QueueChangeCappedCounters(self->player, self->slot, 3);
        }
        return 1;
    }
    return 0;
}
