#include "../game/ov002_effect_steps.h"

extern int Ov002_DestroyValidTargetSlots(Ov002Effect *effect);

int Ov002_ResolveDestroySelectedSlots(Ov002Effect *effect) {
    Ov002_DestroyValidTargetSlots(effect);
    return 0;
}
