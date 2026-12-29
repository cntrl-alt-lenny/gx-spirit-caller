#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_costs.h"

int Ov002_GetHandSendCostCount(Ov002Effect *effect) {
    switch (effect->id) {
    case SPELL_SHIELD_TYPE_8:
    case WICKED_BREAKING_FLAMBERGE_BAOU:
    case TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE:
    case ARMED_DRAGON_LV10:
        return 1;
    case SPELL_REPRODUCTION:
    case TRANSCENDENT_WINGS:
    case PHANTASMAL_MARTYRS:
        return 2;
    default:
        return 0;
    }
}
