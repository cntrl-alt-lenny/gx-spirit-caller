#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_CountMonsters(int player);

int Ov002_AiUsesDiffusionWaveMotion(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    return Ov002_CountMonsters(1 - effect->player) >= 3;
}
