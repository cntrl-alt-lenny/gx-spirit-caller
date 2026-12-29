#include "../game/ov002_summon.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateOnOpposingSummonWithSpace(Ov002Effect *effect, Ov002Effect *previous) {
    /* The halfword wraps to zero for a Normal Summon and one for a Flip Summon. */
    if ((u16)(effect->event + (0x10000 - EVENT_NORMAL_SUMMON)) <= 1) {
        if (effect->eventPlayer == effect->player) {
            return 0;
        }
        return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
    }
    return 0;
}
