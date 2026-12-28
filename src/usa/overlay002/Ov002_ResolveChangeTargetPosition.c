#include "../game/ov002_effect.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov002_ResolveChangeTargetPosition(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int location = Ov002_GetTargetSlot(effect, 0);
        Ov002_TryChangePosition(effect, location & 0xff, ((unsigned short)location >> 8) & 0xff, 0,
                0);
    }
    return 0;
}
