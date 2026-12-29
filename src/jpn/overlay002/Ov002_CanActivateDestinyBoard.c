#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CanActivateDestinyBoard(Ov002Effect *self) {
    return Ov002_FindFreeSpellZone(self->player) >= 0;
}
