#include "game/ov002_piles.h"
#include "game/ov002_queue_moves.h"

/* Flag 1: the cards are removed from play instead of sent to the Graveyard. */
void Ov002_RemoveDeckTopFromPlay(int player, int count, int opposingEffect) {
    Ov002_QueueSendDeckTop(player, count, opposingEffect, 1);
}
