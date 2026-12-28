#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueLoseLifePointsKindThree(int player, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);

/* On an unnegated off-field trigger, bit 23 adds the gain before the loss of 5000. */
int Ov002_ResolveGain3000OrLose5000(Ov002Effect *effect) {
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
