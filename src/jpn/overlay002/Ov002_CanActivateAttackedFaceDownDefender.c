#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CanActivateAttackedFaceDownDefender(Ov002Effect *self) {
    return Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, EFFECT_KEY_FACE_DOWN_TARGET) != 0;
}
