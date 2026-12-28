#include "../game/ov002_summon.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);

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
