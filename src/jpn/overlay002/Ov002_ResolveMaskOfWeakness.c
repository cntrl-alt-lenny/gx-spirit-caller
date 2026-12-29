#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

int Ov002_ResolveMaskOfWeakness(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        u32 target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (SLOT(player, slot).faceUp != 0) {
            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, 700);
        }
    }
    return 0;
}
