#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsAmazoness(int id) {
    switch (id) {
    case 5182:
    case AMAZON_ARCHER:
    case AMAZONESS_SWORDS_WOMAN:
    case AMAZONESS_ARCHERS:
    case 5291:
    case 5295:
    case AMAZONESS_SPELLCASTER:
    case AMAZONESS_PALADIN:
    case 5646:
    case AMAZONESS_TIGER:
        return 1;
    default:
        return 0;
    }
}
