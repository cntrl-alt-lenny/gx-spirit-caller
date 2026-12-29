#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveNegateDestroyAndDraw(Ov002Effect *effect, Ov002Effect *previous) {
    int step = EFFECTS.resolveResult;

    if (step != 0x7f) {
        if (step == 0x80) {
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
            if (previous->slot <= FIELD_SLOT) {
                if (Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot) != 0) {
                    return 0x7f;
                }
            }
        }
    } else {
        Ov002_QueueEffectDraw(effect->player, 1);
    }
    return 0;
}
