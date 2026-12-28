#include "../game/ov002_ai.h"

extern int Ov002_AiHasDiscardCandidate(int player);
extern int Ov002_AiHasFittingOpposingSlot(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiUsesCard6643(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    return Ov002_AiHasFittingOpposingSlot(effect, previous);
}
