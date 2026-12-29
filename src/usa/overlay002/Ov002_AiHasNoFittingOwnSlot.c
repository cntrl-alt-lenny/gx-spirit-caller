#include "../game/ov002_ai.h"

int Ov002_AiHasNoFittingOwnSlot(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    return Ov002_CountFittingSlotsOf(effect, effect->player) == 0;
}
