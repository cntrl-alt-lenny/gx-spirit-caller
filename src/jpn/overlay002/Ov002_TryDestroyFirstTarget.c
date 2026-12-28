#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);

int Ov002_TryDestroyFirstTarget(Ov002Effect *effect) {
    int target;
    u16 location;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        location = (u16)target;
        player = target & 0xff;
        slot = (location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            if (Ov002_TryDestroySlot(effect, player, slot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
