#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesCard6643(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    return Ov002_AiHasFittingOpposingSlot(effect, previous);
}
