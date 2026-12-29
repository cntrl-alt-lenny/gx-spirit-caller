#include "../game/ov002_field.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanSetMonster(int player) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0 &&
            Ov002_IsNormalSummonAllowed(player) == 0) {
        return 0;
    }
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, NON_AGGRESSION_AREA) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, LAVA_GOLEM) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a92) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a1b) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1436) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(player, 0x1972, -1) == 0) {
        return 1;
    }
    return 0;
}
