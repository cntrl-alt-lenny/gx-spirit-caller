#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;
int Ov002_CanActivateOxygeddon(Ov002Effect *self) {
    return Ov002_SlotHasEffectValue(self->player, PLAYER_EFFECTS, self->id, self->copy) != 0;
}
