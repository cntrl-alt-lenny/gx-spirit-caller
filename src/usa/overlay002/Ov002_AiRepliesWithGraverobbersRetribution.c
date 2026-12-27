#include "../game/ov002_ai.h"

extern int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect);
extern int Ov002_CountRemovedMonstersExceptValue80(unsigned int);

int Ov002_AiRepliesWithGraverobbersRetribution(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect) == 0) {
        return 0;
    }
    return Ov002_CountRemovedMonstersExceptValue80(1 - effect->player);
}
