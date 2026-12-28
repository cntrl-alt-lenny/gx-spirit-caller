#include "../game/ov002_effect_steps.h"

#define STORED_TARGETS 5            /* places in Ov002Effect.targets */

extern void Ov002_StoreListTargetCopy(Ov002Effect *self, unsigned int side, unsigned int slot,
        unsigned int card);
extern void Ov002_QueueShowTarget(int player, int area, int copy, int index);

/* Adds a card picked by its copy number to the effect's targets. The first five are stored on the
 * effect; at the sixth it notes where the rest start in the shared ring. */
void Ov002_AddListTarget(Ov002Effect *self, int player, int area, int copy) {
    if (self->targetCount < STORED_TARGETS) {
        Ov002_StoreListTargetCopy(self, player, area, copy);
    } else if (self->targetCount == STORED_TARGETS) {
        /* targetBase, just behind targets: the original works out the address from the count. */
        *(u16 *)((char *)self + self->targetCount * 2 + 8) = EFFECTS.nextExtraTarget;
    }
    Ov002_QueueShowTarget(player, area, copy, self->targetCount);
    self->targetCount++;
}
