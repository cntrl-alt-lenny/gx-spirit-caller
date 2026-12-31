#include "game/card_ids.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

/* Only the last card check depends on whose turn it is. */
int Ov002_ShouldOpenHand(int player) {
    int other = 1 - player;

    if (Ov002_CountActiveCardsOf(other, THE_EYE_OF_TRUTH, -1) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(0x1340) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(other, 0x17e7, -1) != 0) {
        return 1;
    }
    if (player == data_ov002_022d008c.turnPlayer) {
        if (Ov002_CountActiveCards(RESPECT_PLAY) != 0) {
            return 1;
        }
    }
    return 0;
}
