#include "game/ov002_extra_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanRemoveFromGrave(int player, int gravePlayer) {
    if (Ov002_CountActiveCardsOf(1 - player, KYCOO_THE_GHOST_DESTROYER, -1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(NECROVALLEY) != 0 &&
        Ov002_CountActiveCardsOf(gravePlayer, 0x158B, -1) == 0) {
        return 0;
    }
    return 1;
}
