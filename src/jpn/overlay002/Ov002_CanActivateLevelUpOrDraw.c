/* Ov002_CanActivateLevelUpOrDraw: sub-shape 1 sibling, identical shape to Ov002_StartSilentMagicianLV4. */
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateLevelUpOrDraw(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != 2) return 1;
    return Ov002_CanActivateSendSelfToLevelUp(self, arg);
}
