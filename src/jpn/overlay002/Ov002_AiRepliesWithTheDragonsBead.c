#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiRepliesWithTheDragonsBead(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_RunCanActivateTest(effect, previous) != 2) {
        return 0;
    }
    return Ov002_AiShouldCounterOpposingThreat(effect, previous);
}
