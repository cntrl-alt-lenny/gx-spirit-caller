#include "../game/ov002_effect.h"

extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_QueueChangeUncappedCounters(int bit, int multi, int sentinel);

int Ov002_StartMarkUseAndSpendOneCounter(Ov002Effect *self, Ov002Effect *previous) {
    Ov002_StartMarkOncePerTurn(self, previous);
    Ov002_QueueChangeUncappedCounters(self->player, self->slot, ~0);
    return 1;
}
