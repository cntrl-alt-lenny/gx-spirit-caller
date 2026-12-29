#include "game/ov002_effect_cards.h"
#include "../game/ov002_chain.h"

int Ov002_IsSummonResponseCard(int a) {
    switch (a) {
    case SOLEMN_JUDGMENT:
    case HORN_OF_HEAVEN:
    case ROYAL_OPPRESSION:
    case TRIAGE:
    case FORCED_BACK:
    case BLACK_HORN_OF_HEAVEN:
        return 1;
    default:
        return 0;
    }
}
