#include "../game/ov002_chain.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);

int Ov002_ResolveBottomlessTrapHole(Ov002Effect *effect) {
    int mask = Ov002_GetFittingSlots(effect);
    Ov002_RemoveSlotsFromPlay(effect, mask, 2);
    return 0;
}
