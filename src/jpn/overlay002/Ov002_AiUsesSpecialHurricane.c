#include "../game/ov002_ai.h"

int Ov002_AiUsesSpecialHurricane(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiCanPayDiscard(effect, previous) == 0) {
        return 0;
    }
    return Ov002_AiHasNoFittingOwnSlot(effect, previous);
}
