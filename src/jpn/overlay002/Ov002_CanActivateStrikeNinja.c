#include "game/ov002_areas.h"
#include "ov002_core.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_effects.h"

#include "../game/ov002_effect.h"

int Ov002_CanActivateStrikeNinja(Ov002Effect *self) {
    if (Ov002_SlotHasEffectValue(self->player, PLAYER_EFFECTS, 0x16b8, self->copy) != 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(self->player, self->player) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(self->player, self->id, 0) >= 2;
}
