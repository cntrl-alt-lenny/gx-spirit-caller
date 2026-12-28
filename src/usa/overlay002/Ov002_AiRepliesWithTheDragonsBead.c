#include "../game/ov002_ai.h"

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_AiShouldCounterOpposingThreat(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiRepliesWithTheDragonsBead(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_RunCanActivateTest(effect, previous) != 2) {
        return 0;
    }
    return Ov002_AiShouldCounterOpposingThreat(effect, previous);
}
