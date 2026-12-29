#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_costs.h"

int Ov002_GetEffectDrawSides(int id)
{
    switch (id) {
    case GRACEFUL_CHARITY:
    case POT_OF_GREED:
    case UPSTART_GOBLIN:
    case MONSTER_RECOVERY:
    case JAR_OF_GREED:
    case SUPER_REJUVENATION:
    case RECKLESS_GREED:
    case CARD_OF_SANCTITY:
    case ROYAL_MAGICAL_LIBRARY:
    case JAR_ROBBER:
    case 0x16c1:
    case CHAOS_GREED:
    case RELOAD:
    case 0x1748:
    case 0x1774:
    case CORPSE_OF_YATA_GARASU:
    case 0x1790:
    case GOOD_GOBLIN_HOUSEKEEPING:
    case POT_OF_AVARICE:
    case MAGICAL_MALLET:
    case TREASURE_MAP:
    case SUPERCHARGE:
    case ACCUMULATED_FORTUNE:
    case DESTINY_DRAW:
    case 0x1b59:
        return 1;
    case DISTURBANCE_STRATEGY:
    case MIND_WIPE:
    case HEAVY_SLUMP:
    case LEVEL_MODULATION:
        return 2;
    case CARD_DESTRUCTION:
    case DRAGGED_DOWN_INTO_THE_GRAVE:
    case DAMAGE_POLYLIZER:
    case 0x1b5a:
        return 3;
    case CARD_OF_SAFE_RETURN:
    case HEART_OF_THE_UNDERDOG:
    case CARD_7:
    case NECKLACE_OF_COMMAND:
    case LIGHTEN_THE_LOAD:
    case FUH_RIN_KA_ZAN:
    case ELEMENTAL_HERO_BUBBLEMAN:
    case 0x191a:
        break;
    }
    return 0;
}
