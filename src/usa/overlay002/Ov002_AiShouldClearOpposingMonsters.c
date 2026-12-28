#include "../game/ov002_ai.h"

extern int Ov002_AiAtRiskOfLethalAttack(int player);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

int Ov002_AiShouldClearOpposingMonsters(Ov002Effect *effect) {
    if (Ov002_AiAtRiskOfLethalAttack(effect->player) != 0) {
        return 1;
    }
    if (Ov002_AiCompareBoards(effect->player) < -2) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) >= 2;
}
