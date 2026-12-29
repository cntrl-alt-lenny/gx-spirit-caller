#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateGrandConvergence(Ov002Effect *self) {
    return Ov002_CountFaceUpSlotMatches(self->player, MACRO_COSMOS) > 0;
}
