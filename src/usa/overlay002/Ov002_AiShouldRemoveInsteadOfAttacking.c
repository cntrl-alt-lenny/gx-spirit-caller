#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_prediction.h"

int Ov002_AiShouldRemoveInsteadOfAttacking(Ov002Effect *effect) {
    if (!Ov002_CountFittingSlotsOf(effect, 1 - effect->player)) {
        return 0;
    }
    if (DUEL.phase == 4) {
        return 1;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0)) {
        return 1;
    }
    if (!Ov002_CanStillEnterBattlePhase(effect->player)) {
        return 1;
    }
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 1;
    }
    return Ov002_AiChooseAttacker(effect->player, 0) == 0;
}
