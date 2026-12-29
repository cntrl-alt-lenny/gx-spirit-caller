#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"

int Card_IsInNeosGroup(int card) {
    switch (card) {
    case ELEMENTAL_HERO_NEOS:
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 1;
    default:
        return 0;
    }
}
