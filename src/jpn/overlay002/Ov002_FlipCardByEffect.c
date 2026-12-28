#include "../game/ov002_chain.h"

extern void Ov002_QueueFlipCard(int player, int index, int checkFlip, int card, int extra);

/* Queues the flip of a slot with the effect's card as the cause; the last argument of
 * Ov002_QueueFlipCard says whether the slot is on the other side than the effect's player. */
void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip) {
    Ov002_QueueFlipCard(player, slot, checkFlip, effect->id, player != effect->player);
}
