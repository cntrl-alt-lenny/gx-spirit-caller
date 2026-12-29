#include "../game/card_tests.h"
#include "game/ov002_ai_cards.h"

int Card_IsFusionSubstitute(int card) {
    switch (card) {
    case GODDESS_WITH_THE_THIRD_EYE:
    case BEASTKING_OF_THE_SWAMPS:
    case VERSAGO_THE_DESTROYER:
    case MYSTICAL_SHEEP_1:
    case KING_OF_THE_SWAMP:
    case THE_LIGHT_HEX_SEALED_FUSION:
    case THE_DARK_HEX_SEALED_FUSION:
    case THE_EARTH_HEX_SEALED_FUSION:
        return 1;
    default:
        return 0;
    }
}
