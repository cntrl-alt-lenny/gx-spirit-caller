#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Queues the destruction of a card in the Extra Deck of player. */
void Ov002_DestroyExtraDeckCard(int player, int index, int opposing) {
    Ov002_QueueDestroyCardOutsideField(player, EXTRA_DECK, index,
            Ov002_GetCardWord(player, EXTRA_DECK, index), opposing);
}
