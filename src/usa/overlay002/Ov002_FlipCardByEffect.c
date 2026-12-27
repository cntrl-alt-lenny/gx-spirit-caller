/* Ov002_FlipCardByEffect: forward (arg1,arg2,arg3, self->f0, arg1!=self->b0) to
 * Ov002_QueueFlipCard; the 5th (stacked) arg is the bit0-compare computed first.
 * self->b0 = bit0 of the u16 at +2 (lsl#31;lsr#31 -> bitfield, folded into cmp). */
#include "ov002_core.h"

extern void Ov002_QueueFlipCard(int player, int index, int checkFlip, int card, int extra);

void Ov002_FlipCardByEffect(struct Ov002Self *self, int arg1, int arg2, int arg3) {
    Ov002_QueueFlipCard(arg1, arg2, arg3, self->f0, arg1 != self->b0);
}
