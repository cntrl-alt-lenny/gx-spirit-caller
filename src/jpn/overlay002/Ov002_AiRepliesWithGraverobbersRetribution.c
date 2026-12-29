#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_card_search.h"

int Ov002_AiRepliesWithGraverobbersRetribution(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect) == 0) {
        return 0;
    }
    return Ov002_CountRemovedMonstersExceptValue80(1 - effect->player);
}
