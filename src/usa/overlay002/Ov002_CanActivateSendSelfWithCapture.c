#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateSendSelfWithCapture(Ov002Effect *effect, Ov002Effect *context) {
    int r = Ov002_GetCaptureSource(effect->player, effect->slot);

    if (r == 0xffff) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
