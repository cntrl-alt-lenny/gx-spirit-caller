#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveDarkMirrorForce(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov002_RemoveSlotsFromPlay(effect, Ov002_GetFittingSlots(effect), 0);
    return 0;
}
