#include "game/ov002_effect_cards.h"
#include "../game/card_properties.h"
#include "../game/card_tests.h"

int Card_MatchesDarkMagician(int card) {
    return Card_HasSameName(DARK_MAGICIAN, card);
}
