#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

/* While the attack is pending, try to protect the face-up defender from battle destruction. */
int Ov002_ResolvePreventDefenderBattleDestruction(Ov002Effect *effect) {
    u32 flags = TURN.flags;

    if (flags & 1) {
        return 0;
    }
    if (!((flags >> 1) & 1)) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = (u8)target;
        u16 location = target;
        int slot = (u8)(location >> 8);

        if (SLOT(player, slot).faceUp != 0) {
            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 4, 0);
        }
    }
    return 0;
}
