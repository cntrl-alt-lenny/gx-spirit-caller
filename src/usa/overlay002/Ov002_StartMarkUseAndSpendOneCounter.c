#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartMarkUseAndSpendOneCounter(Ov002Effect *self, Ov002Effect *previous) {
    Ov002_StartMarkOncePerTurn(self, previous);
    Ov002_QueueChangeUncappedCounters(self->player, self->slot, ~0);
    return 1;
}
