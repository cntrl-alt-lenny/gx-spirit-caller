#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveBottomlessTrapHole(Ov002Effect *effect) {
    int mask = Ov002_GetFittingSlots(effect);
    Ov002_RemoveSlotsFromPlay(effect, mask, 2);
    return 0;
}
