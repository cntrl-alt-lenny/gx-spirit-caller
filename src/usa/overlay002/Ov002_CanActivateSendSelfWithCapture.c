#include "../game/ov002_effect_steps.h"

extern int Ov002_GetCaptureSource(int side, int slot);
extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *, int);

int Ov002_CanActivateSendSelfWithCapture(Ov002Effect *effect, int context) {
    int r = Ov002_GetCaptureSource(effect->player, effect->slot);

    if (r == 0xffff) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
