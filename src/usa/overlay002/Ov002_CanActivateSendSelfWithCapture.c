#include "../game/ov002_effect_steps.h"

extern u16 Ov002_GetCaptureSource(int side, int slot);
extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *, Ov002Effect *previous);

int Ov002_CanActivateSendSelfWithCapture(Ov002Effect *effect, Ov002Effect *context) {
    int r = Ov002_GetCaptureSource(effect->player, effect->slot);

    if (r == 0xffff) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
