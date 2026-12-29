#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_prediction.h"

int Ov002_AiIsRiskyBattleTarget(int id) {
    switch (id) {
    case D_D_WARRIOR:
    case RELINQUISHED:
    case THOUSAND_EYES_RESTRICT:
    case REFLECT_BOUNDER:
    case WALL_OF_ILLUSION:
    case AMAZONESS_SWORDS_WOMAN:
    case METAL_FIEND_TOKEN:
    case D_D_WARRIOR_LADY:
    case D_D_ASSAILANT:
        return 1;
    default:
        return 0;
    }
}
