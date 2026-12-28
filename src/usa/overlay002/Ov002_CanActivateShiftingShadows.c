/* Return 2 if the once-per-turn check passes and at least two slots fit. */

#include "../game/ov002_effect.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);

int Ov002_CanActivateShiftingShadows(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0)
        return 0;
    if (Ov002_CountFittingSlots(self) >= 2)
        return 2;
    return 0;
}
