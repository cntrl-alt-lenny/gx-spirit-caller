#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "ov002_core.h"

int Ov002_StartDarkRoomOfNightmare(Ov002Effect *self) {
    self->targets[0] = (int)gOv002_Duel.players[self->player & 1].slots[self->slot].counter;
    Ov002_QueueSetSlotFlag(self->player, self->slot, 5, 0);
    Ov002_QueueSetSlotCounter(self->player, self->slot, 0);
    return 1;
}
