#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartPitchBlackPowerStone(Ov002Effect *self, Ov002Effect *previous) {
    if (Ov002_StartOfferEffectAndApplyCost(self, previous) != 0) {
        if (self->category == 0) {
            Ov002_QueueChangeCappedCounters(self->player, self->slot, 3);
        }
        return 1;
    }
    return 0;
}
