#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesHHeatedHeart(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    return Ov002_CountMonstersByPosition(1 - effect->player, 1) != 0;
}
