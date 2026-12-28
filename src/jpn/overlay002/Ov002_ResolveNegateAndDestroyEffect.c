#include "../game/ov002_effect_steps.h"

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);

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
