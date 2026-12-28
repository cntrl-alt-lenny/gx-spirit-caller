#include "../game/ov002_ai.h"

extern int Ov002_AiHasDiscardCandidate(int player);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

int Ov002_AiCanDiscardToHitMoreOpposingSlots(Ov002Effect *effect) {
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    {
        int result1 = Ov002_CountFittingSlotsOf(effect, 1 - effect->player);
        int result2 = Ov002_CountFittingSlotsOf(effect, effect->player);
        return result1 > result2;
    }
}
