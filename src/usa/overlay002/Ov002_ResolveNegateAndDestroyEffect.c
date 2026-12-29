#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveNegateAndDestroyEffect(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    if (previous->slot <= FIELD_SLOT) {
        Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot);
    }
    return 0;
}
