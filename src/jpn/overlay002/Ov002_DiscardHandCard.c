#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags,
        int destination, int discard,
        int reason);

/* `opposing` is not 0 when the other player's effect causes the discard. */
void Ov002_DiscardHandCard(int player, int handIndex, int opposing) {
    if (handIndex < 0) {
        return;
    }
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, HAND, handIndex),
            (opposing != 0) ? 1 : 0, GRAVE, 1, 0);
}
