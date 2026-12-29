#include "game/ov002_areas.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanSetSpellOrTrap(int player) {
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2) != 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a1b) == 0;
}
