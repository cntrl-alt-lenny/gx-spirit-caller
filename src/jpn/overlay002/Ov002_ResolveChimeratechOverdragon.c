#include "../game/ov002_chain.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_SendSlotsToGrave(Ov002Effect *effect, int mask);

int Ov002_ResolveChimeratechOverdragon(Ov002Effect *effect) {
    Ov002_SendSlotsToGrave(effect, Ov002_GetFittingSlots(effect));
    return 0;
}
