#include "game/ov002_piles.h"
#include "game/ov002_queue_moves.h"

/* A card effect may still remove the cards from play instead. */
void Ov002_SendDeckTopToGrave(int player, int count, int opposingEffect) {
    Ov002_QueueSendDeckTop(player, count, opposingEffect, 0);
}
