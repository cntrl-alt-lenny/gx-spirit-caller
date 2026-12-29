#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_leave_field.h"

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
