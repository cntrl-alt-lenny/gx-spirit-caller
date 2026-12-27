#include "../game/ov002_ai.h"

extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiHasNoFittingOwnSlot(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiUsesSpecialHurricane(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiCanPayDiscard(effect, previous) == 0) {
        return 0;
    }
    return Ov002_AiHasNoFittingOwnSlot(effect, previous);
}
