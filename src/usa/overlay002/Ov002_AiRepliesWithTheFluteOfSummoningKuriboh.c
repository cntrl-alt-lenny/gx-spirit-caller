#include "../game/ov002_ai.h"

extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiIsFirstTargetOrBroadThreat(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiRepliesWithTheFluteOfSummoningKuriboh(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Ov002_AiHasListableCards(effect, previous) == 0) {
        return 0;
    }
    return Ov002_AiIsFirstTargetOrBroadThreat(effect, previous);
}
