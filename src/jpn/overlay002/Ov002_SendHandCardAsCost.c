#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags,
        int destination,
        int discard, int reason);

void Ov002_SendHandCardAsCost(int player, int handIndex) {
    if (handIndex < 0) {
        return;
    }
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, HAND, handIndex), 0, GRAVE, 0,
            1);
}
