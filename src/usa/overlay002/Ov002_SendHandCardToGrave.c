#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

void Ov002_SendHandCardToGrave(int player, void *card, int flags) {
    Ov002_QueueHandCardDeparture(player, card, flags, GRAVE, 0, 0);
}
