#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

int Ov002_AiShouldClearOpposingMonsters(Ov002Effect *effect) {
    if (Ov002_AiAtRiskOfLethalAttack(effect->player) != 0) {
        return 1;
    }
    if (Ov002_AiCompareBoards(effect->player) < -2) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) >= 2;
}
