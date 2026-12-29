#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiRepliesWithSnakeFang(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_AiIsFirstTargetOrBroadThreat(effect, previous);
}
