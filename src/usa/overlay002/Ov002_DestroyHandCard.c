#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue_moves.h"

/* Queues the destruction of a card in the hand of player. */
void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing) {
    Ov002_QueueDestroyCardOutsideField(player, HAND, index, card, opposing);
}
