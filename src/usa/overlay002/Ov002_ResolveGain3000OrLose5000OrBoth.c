#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve.h"

/* A negated effect does nothing. Otherwise an off-field trigger loses 5000 Life Points,
 * with a gain of 3000 first if bit 23 is set. Other triggers grant 3000 Life Points. */
int Ov002_ResolveGain3000OrLose5000OrBoth(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->category != OFF_FIELD_TRIGGER) {
        Ov002_QueueGainLifePoints(effect->player, 3000);
    } else {
        if ((effect->value << 8) >> 31) {
            Ov002_QueueGainLifePoints(effect->player, 3000);
        }
        Ov002_QueueLoseLifePointsKindThree(effect->player, 5000);
    }
    return 0;
}
