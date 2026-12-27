#include "../game/ov002_ai.h"

extern int Ov002_AiShouldCounterOpposingThreat(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiHasNoOwnSummonEvent(Ov002Effect *effect);

int Ov002_AiRepliesWithSolemnJudgment(Ov002Effect *effect, Ov002Effect *previous) {
    int lifePoints = DUEL.players[effect->player & 1].lifePoints;

    if (lifePoints > 2500) {
        return 0;
    }
    if (previous != 0) {
        return Ov002_AiShouldCounterOpposingThreat(effect, previous);
    }
    return Ov002_AiHasNoOwnSummonEvent(effect);
}
