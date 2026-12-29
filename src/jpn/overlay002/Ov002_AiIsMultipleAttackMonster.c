#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_prediction.h"

int Ov002_AiIsMultipleAttackMonster(int cardId) {
    switch (cardId) {
    case ASURA_PRIEST:
    case 0x1644:
    case 0x186c:
    case ELEMENTAL_HERO_WILDEDGE:
    case 0x19c1:
    case CHIMERATECH_OVERDRAGON:
    case ULTIMATE_TYRANNO:
        return 1;
    default:
        return 0;
    }
}
