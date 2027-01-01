#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_field_counts.h"

/* Standby skips the opposing zone check. */

typedef unsigned short u16;

int Ov002_CanActivateWithOpposingZoneOrStandby(Ov002Effect *self) {
    if (self->event == EVENT_STANDBY) {
        return 1;
    }
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->player) != 0;
}
