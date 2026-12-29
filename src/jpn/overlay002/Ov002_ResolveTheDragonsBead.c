#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve.h"

/* Does nothing while targets[2] is 0. */
int Ov002_ResolveTheDragonsBead(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->targets[2] == 0) {
        return 0;
    }
    previous->effectNegated = 1;
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    Ov002_DestroySlot(effect, previous->player, previous->slot);
    return 0;
}
