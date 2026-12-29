#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_display_commands.h"

#define STORED_TARGETS 5            /* places in Ov002Effect.targets */

/* At the sixth target, save the starting index in the shared ring. */
void Ov002_AddListTarget(Ov002Effect *self, int player, int area, int copy) {
    if (self->targetCount < STORED_TARGETS) {
        Ov002_StoreListTargetCopy(self, player, area, copy);
    } else if (self->targetCount == STORED_TARGETS) {
        /* The original indexes from the first target to the adjacent targetBase. */
        *(u16 *)((char *)&self->targets + self->targetCount * sizeof(u16)) =
                EFFECTS.nextExtraTarget;
    }
    Ov002_QueueShowTarget(player, area, copy, self->targetCount);
    self->targetCount++;
}
