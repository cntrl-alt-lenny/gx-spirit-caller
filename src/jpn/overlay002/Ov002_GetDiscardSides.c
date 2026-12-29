#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"

/* Bit 0 marks the effect player's hand, bit 1 the other hand. */
int Ov002_GetDiscardSides(Ov002Effect *effect) {
    switch (effect->id) {
    case GRACEFUL_CHARITY:
    case THE_CHEERFUL_COFFIN:
    case BECKONING_LIGHT:
    case DARK_WORLD_LIGHTNING:
    case TREASURE_MAP:
        return 1;
    case HIRO_S_SHADOW_SCOUT:
    case CONFISCATION:
    case DELINQUENT_DUO:
    case FENGSHENG_MIRROR:
    case SMOKE_GRENADE_OF_THE_THIEF:
    case DROP_OFF:
    case HELPOEMER:
    case 0x176c:
    case THESTALOS_THE_FIRESTORM_MONARCH:
        return 2;
    case 0x199b:
        if (effect->category == 3) {
            return 2;
        }
        break;
    case MORPHING_JAR:
    case CARD_DESTRUCTION:
    case RIGRAS_LEEVER:
    case DRAGGED_DOWN_INTO_THE_GRAVE:
    case ROYAL_TRIBUTE:
    case THE_LAW_OF_THE_NORMAL:
    case MIND_CRUSH:
    case 0x1b5a:
        return 3;
    }
    return 0;
}
