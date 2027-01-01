#include "game/ov002_effect.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_queue.h"

/* Opens the other player's hand and leaves 60 frames to look at it. */
int Ov002_ResolveTheEyeOfTruth(Ov002Effect *effect) {
    Ov002_QueueSetHandOpen(1 - effect->player, 1);
    Ov002_QueueWait(60);
    return 0;
}
