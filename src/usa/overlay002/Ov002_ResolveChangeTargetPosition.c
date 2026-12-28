#include "../game/ov002_effect.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int idx, int arg3, int arg4);

int Ov002_ResolveChangeTargetPosition(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int v = Ov002_GetTargetSlot(effect, 0);
        Ov002_TryChangePosition(effect, v & 0xff, ((unsigned short)v >> 8) & 0xff, 0, 0);
    }
    return 0;
}
