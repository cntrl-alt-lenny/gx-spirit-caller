#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Queue a draw caused by a card effect. */

int Ov002_QueueEffectDraw(int player, int count) {
    return Ov002_QueueDrawCards(player, count, 0x1);
}
