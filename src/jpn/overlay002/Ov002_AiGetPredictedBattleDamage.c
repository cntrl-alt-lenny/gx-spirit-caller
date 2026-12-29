#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

int Ov002_AiGetPredictedBattleDamage(int player) {
    Ov002Slot backup[2][MONSTER_SLOTS];

    if (AI_STATE.predictionReady == 0) {
        Ov002_AiSaveMonsterRows(backup, player);
        Ov002_AiSimulateAttackPositions(player);
        AI_STATE.predictedDamage = Ov002_AiSimulateBattle(player);
        AI_STATE.predictionReady = 1;
        Ov002_AiRestoreMonsterRows(backup, player);
    }
    return AI_STATE.predictedDamage;
}
