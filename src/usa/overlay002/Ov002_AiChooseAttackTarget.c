#include "../game/ov002_prediction.h"

int Ov002_AiChooseAttackTarget(int player, int attackerSlot, int checkCost, int mandatory) {
    Ov002_AiCacheBattleStats(player);
    return Ov002_AiEvaluateAttackTargets(player, attackerSlot, checkCost, &AI_ATTACK, mandatory);
}
