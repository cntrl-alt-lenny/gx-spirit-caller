#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_field_counts.h"

typedef unsigned short u16;
int Ov002_CanActivateTheFirstSarcophagus(Ov002Effect *self) {
    if (self->event == EVENT_END_PHASE) {
        return Ov002_CountFreeSpellZones(self->player) > 0;
    }
    return 1;
}
