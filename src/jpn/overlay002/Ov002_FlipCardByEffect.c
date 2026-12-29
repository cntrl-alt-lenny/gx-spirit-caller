#include "../game/ov002_chain.h"
#include "../game/ov002_queue.h"

/* Queues the flip of a slot with the effect's card as the cause; the last argument of
 * Ov002_QueueFlipCard says whether the slot is on the other side than the effect's player. */
void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip) {
    Ov002_QueueFlipCard(player, slot, checkFlip, effect->id, player != effect->player);
}
