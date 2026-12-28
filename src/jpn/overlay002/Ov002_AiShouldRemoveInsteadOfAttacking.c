#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiChooseAttacker(int player, int mandatory);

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
