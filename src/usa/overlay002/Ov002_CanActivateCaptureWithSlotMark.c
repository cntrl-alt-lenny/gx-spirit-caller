#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateCaptureMonster(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateCaptureWithSlotMark(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_SlotHasEffect(effect->player, effect->slot, effect->id) == 0) {
        return 0;
    }
    return Ov002_CanActivateCaptureMonster(effect, context);
}
