#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiHasFittingOpposingSlot(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
}
