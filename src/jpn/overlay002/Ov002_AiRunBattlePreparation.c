#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_AiTrySpecialSummon(int player, int allowTributes);
extern int Ov002_AiTryEffectsAndFlips(int player);
extern int Ov002_AiGetPredictedBattleDamage(int player);
extern int Ov002_AiTryChangePosition(int player, int slot, int ignoreAttackScores);

int Ov002_AiRunBattlePreparation(void) {
    int player = TURN.turnPlayer;
    int i;

    switch (AI_STATE.substep) {
    case 0:
        if ((unsigned int)TURN.phase >= BATTLE_PHASE) {
            return 1;
        }
        if (Ov002_AiTrySpecialSummon(player, 0)) {
            return 0;
        }
        AI_STATE.substep++;
    case 1:
        if (Ov002_AiTryEffectsAndFlips(player)) {
            return 0;
        }
        AI_STATE.substep++;
    case 2:
        Ov002_AiGetPredictedBattleDamage(player);
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (Ov002_AiTryChangePosition(player, i, 0)) {
                return 0;
            }
        }
        AI_STATE.substep++;
    case 3:
        if (Ov002_AiTryEffectsAndFlips(player)) {
            return 0;
        }
        AI_STATE.substep++;
    case 4:
        return 1;
    default:
        return 1;
    }
}
