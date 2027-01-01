/* 1 for the cards with an effect that is used from the hand. */
#include "game/card_ids.h"
#include "game/card_rules.h"

int Card_HasHandActivation(int x) {
    switch (x) {
    case KURIBOH:
    case COCOON_OF_EVOLUTION:
    case THUNDER_DRAGON:
    case 0x158a:
    case 0x1594:
    case 0x168f:
    case 0x1774:
    case KING_OF_THE_SWAMP:
    case 0x1a24:
    case 0x1a25:
    case 0x1a60:
    case 0x1b41:
    case 0x1b42:
    case 0x1b43:
    case 0x1b44:
        return 1;
    default:
        return 0;
    }
}
