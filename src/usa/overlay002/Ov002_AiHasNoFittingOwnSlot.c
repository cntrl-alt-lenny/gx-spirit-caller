#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, unsigned int player);

int Ov002_AiHasNoFittingOwnSlot(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    return Ov002_CountFittingSlotsOf(effect, effect->player) == 0;
}
