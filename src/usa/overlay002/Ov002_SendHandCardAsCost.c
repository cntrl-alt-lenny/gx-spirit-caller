#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue_moves.h"

void Ov002_SendHandCardAsCost(int player, int handIndex) {
    if (handIndex < 0) {
        return;
    }
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, HAND, handIndex), 0, GRAVE, 0,
            1);
}
