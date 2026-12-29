#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveReturnTargetToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int packed;
    int player;
    int slot;

    if (Ov002_IsTargetStillThere(effect, 0, &packed)) {
        player = packed & 0xff;
        slot = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToHand(effect, player, slot);
        }
    }
    return 0;
}
