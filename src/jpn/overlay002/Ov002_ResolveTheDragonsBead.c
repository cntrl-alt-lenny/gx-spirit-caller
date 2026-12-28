#include "../game/ov002_chain.h"

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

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
