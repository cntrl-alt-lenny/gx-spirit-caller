#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Queues the destruction of a card in the Deck of player. */
void Ov002_DestroyDeckCard(int player, int index, int opposing) {
    Ov002_QueueDestroyCardOutsideField(player, DECK, index, Ov002_GetCardWord(player, DECK, index),
            opposing);
}
