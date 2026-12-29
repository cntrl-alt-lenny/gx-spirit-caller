#include "../game/ov002_ai.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prediction.h"

s32 Ov002_AiUsesBigWaveSmallWave(Ov002Effect *effect) {
    s32 targets;
    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    targets = Ov002_CountFittingSlots(effect);
    return targets <= Ov002_CountListableCards(effect->player, effect->id, 0);
}
