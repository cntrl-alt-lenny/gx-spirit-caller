#include "game/ov002_piles.h"
#include "game/ov002_queue_moves.h"

/* Moves a card from the Deck to the hand and shows it. Returns 0 if it is not in the Deck. */
int Ov002_AddDeckCardToHand(int player, void *card) {
    return Ov002_QueueMoveCopyDeckToHand(player, card, 1);
}
