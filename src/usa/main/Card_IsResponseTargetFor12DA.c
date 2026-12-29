#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/card_tests.h"

int Card_IsResponseTargetFor12DA(int x) {
    switch (x) {
    case MOOYAN_CURRY:
    case RED_MEDICINE:
    case GOBLIN_S_SECRET_REMEDY:
    case SOUL_OF_THE_PURE:
    case DIAN_KETO_THE_CURE_MASTER:
    case SPARKS:
    case HINOTAMA:
    case FINAL_FLAME:
    case OOKAZI:
    case GRACEFUL_CHARITY:
    case MESMERIC_CONTROL:
    case BLUE_MEDICINE:
    case RAIMEI:
    case POT_OF_GREED:
    case THE_INEXPERIENCED_SPY:
    case THE_CHEERFUL_COFFIN:
    case RESTRUCTER_REVOLUTION:
    case CONFISCATION:
    case DELINQUENT_DUO:
    case THE_FORCEFUL_SENTRY:
    case CEMETARY_BOMB:
        return 1;
    default:
        return 0;
    }
}
