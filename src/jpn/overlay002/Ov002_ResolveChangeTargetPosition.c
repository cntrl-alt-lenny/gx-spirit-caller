#include "../game/ov002_effect.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveChangeTargetPosition(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int location = Ov002_GetTargetSlot(effect, 0);
        Ov002_TryChangePosition(effect, location & 0xff, ((unsigned short)location >> 8) & 0xff, 0,
                0);
    }
    return 0;
}
