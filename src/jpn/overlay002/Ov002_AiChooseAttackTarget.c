#include "../game/ov002_prediction.h"

extern void Ov002_AiCacheBattleStats(int viewer);
extern int Ov002_AiEvaluateAttackTargets(int player, int attacker, int checkCost,
        Ov002AttackPrediction *out, int mandatory);

int Ov002_AiChooseAttackTarget(int player, int attackerSlot, int checkCost, int mandatory) {
    Ov002_AiCacheBattleStats(player);
    return Ov002_AiEvaluateAttackTargets(player, attackerSlot, checkCost, &AI_ATTACK, mandatory);
}
