#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

/* Asks for that move if the target is still there and still fits. */
int Ov002_ResolveSpiritualWindArtMiyabi(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToDeckBottom(effect, player, slot);
        }
    }
    return 0;
}
