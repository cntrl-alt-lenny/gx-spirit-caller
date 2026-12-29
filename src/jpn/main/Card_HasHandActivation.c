/* Card_HasHandActivation (main, class D): membership predicate over a sparse
 * 15-value card-id set. mwcc lowers this as a pure binary-search
 * compare-tree (no jump table). */
#include "game/ov002_ai_cards.h"
#include "../game/card_rules.h"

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
