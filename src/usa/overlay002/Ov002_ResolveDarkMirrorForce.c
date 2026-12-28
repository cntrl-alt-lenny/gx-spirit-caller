#include "../game/ov002_chain.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);

int Ov002_ResolveDarkMirrorForce(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov002_RemoveSlotsFromPlay(effect, Ov002_GetFittingSlots(effect), 0);
    return 0;
}
