#include "game/ov002_effect_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_field.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsPlacedByEffectOnly(int card);

int Ov002_IsSpellTrapSetBlocked(int cardId) {
    if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE) != 0) {
        return 1;
    }
    if (Ov002_IsCardProhibited(cardId, -1) != 0) {
        return 1;
    }
    return Card_IsPlacedByEffectOnly(cardId);
}
