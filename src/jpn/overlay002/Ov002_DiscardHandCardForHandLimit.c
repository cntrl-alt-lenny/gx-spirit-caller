#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_turn.h"

void Ov002_DiscardHandCardForHandLimit(int player, int handIndex) {
    if (handIndex < 0) {
        return;
    }
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, HAND, handIndex), 0, GRAVE, 1, 2);
}
