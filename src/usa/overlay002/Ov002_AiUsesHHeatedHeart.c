#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_AiCompareBoards(unsigned int player);
extern int Ov002_CountMonstersByPosition(unsigned int side, unsigned int id);

int Ov002_AiUsesHHeatedHeart(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    return Ov002_CountMonstersByPosition(1 - effect->player, 1) != 0;
}
