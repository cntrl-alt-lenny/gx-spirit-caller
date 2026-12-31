#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveClearCountersAfterDestruction(Ov002Effect *self) {
    if (Ov002_DestroyValidTargetSlots(self) != 0) {
        int side = self->player;
        int slot = self->slot;
        Ov002Slot *e = &gOv002_Duel.players[side & 1].slots[slot];
        if (self->copy != e->card.index * 2 + e->card.player) {
            return 0;
        }
        if (gOv002_Duel.players[side & 1].slots[slot].active == 0) {
            return 0;
        }
        Ov002_QueueChangeUncappedCounters(side, slot, -gOv002_Duel.players[side & 1].slots[slot].counter);
    }
    return 0;
}
