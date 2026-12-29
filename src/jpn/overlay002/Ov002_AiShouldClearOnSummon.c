#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_prediction.h"

int Ov002_AiShouldClearOnSummon(Ov002Effect *effect) {
    if (Ov002_AiHasNoOwnSummonEvent(effect) != 0) {
        return Ov002_AiCompareBoards(effect->player) < 0;
    }
    return 0;
}
