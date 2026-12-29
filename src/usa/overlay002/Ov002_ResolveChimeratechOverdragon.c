#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveChimeratechOverdragon(Ov002Effect *effect) {
    Ov002_SendSlotsToGrave(effect, Ov002_GetFittingSlots(effect));
    return 0;
}
