#include "game/ov002_effect_cards.h"
#include "../game/card_rules.h"

int Card_TracksSpellActivation(int x) {
    switch (x) {
    case 0x1610:
    case SKILLED_DARK_MAGICIAN:
    case 0x1615:
    case ROYAL_MAGICAL_LIBRARY:
    case 0x1695:
    case TOWER_OF_BABEL:
    case 0x186a:
    case 0x1983:
        return 1;
    default:
        return 0;
    }
}
