#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* `opposing` is not 0 when the other player's effect causes the discard. */
void Ov002_DiscardHandCard(int player, int handIndex, int opposing) {
    if (handIndex < 0) {
        return;
    }
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, HAND, handIndex),
            (opposing != 0) ? 1 : 0, GRAVE, 1, 0);
}
