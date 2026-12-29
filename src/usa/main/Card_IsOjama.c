#include "game/ov002_decision_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsOjama(int id) {
    switch (id) {
    case OJAMA_TRIO:
    case OJAMA_TOKEN_1670:
    case OJAMA_TOKEN_1671:
    case OJAMA_TOKEN_1672:
    case OJAMA_GREEN:
    case OJAMA_YELLOW:
    case OJAMA_BLACK:
    case OJAMA_DELTA_HURRICANE:
    case OJAMA_KING:
    case OJAMUSCLE:
    case OJAMAGIC:
        return 1;
    }
    return 0;
}
