#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern char data_ov002_022cf1a8[];
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int func_ov002_021c9bb4(int arg0);
extern int func_ov002_021c9d34(int arg0);
extern int Ov002_AiCanAffordChainEnergy(int player);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiGetPredictedBattleDamage(int player);

extern int Ov002_AiPickSummonForBattle(int player, int tributeFilter);
extern int Ov002_AiPickMonsterToSummonOrSet(int player, int *setMonster);
/* The existing pointer parameters represent the integer player used here. */
extern int Ov002_AiTryMainPhaseOneCards(int player);
extern int Ov002_AiTryEffectsAndFlips(int player);
extern int Ov002_AiStartSummonOrFlipTribute(int player, int handIndex, int setMonster);
extern int Ov002_AiTryPriorityNormalSummon(int player);

int Ov002_AiRunPreBattleSummons(void) {
    int player = TURN.turnPlayer;
    int set;
    int handIndex;
    int result;

    switch (AI_STATE.substep) {
    case 0:
        AI_STATE.predictionReady = 0;
        if (TURN.turnCount == 0) {
            return 1;
        }
        if (((*(unsigned int *)(data_ov002_022cf1a8 + (player & 1) * sizeof(Ov002Player)) >> 17) &
                1) || !Ov002_AiCanAffordChainEnergy(player) || (!func_ov002_021c9d34(player) &&
                !func_ov002_021c9bb4(player)) || Ov002_CountActiveCardsOf(1 - player,
                SWORDS_OF_REVEALING_LIGHT, -1) > 0) {
            AI_STATE.substep++;
            return 0;
        }
        if (Ov002_AiTryPriorityNormalSummon(player)) {
            return 0;
        }
        if (func_ov002_021c9d34(player)) {
            handIndex = -1;
            if (Ov002_AiFindPreferredTribute(player, 1) >= 0) {
                handIndex = Ov002_AiPickSummonForBattle(player, 1);
            } else if (Ov002_AiGetPredictedBattleDamage(player)) {
                handIndex = Ov002_AiPickSummonForBattle(player, 0);
            }
            if (handIndex == -1) {
                handIndex = Ov002_AiPickSummonForBattle(player, -1);
            }
            if (handIndex >= 0) {
                if (Ov002_AiStartSummonOrFlipTribute(player, handIndex, 0) == 0) {
                    return 0;
                }
            }
        }
        AI_STATE.substep++;
        return 0;
    case 1:
        if (Ov002_AiCompareBoards(player) >= 0) {
            if (Ov002_AiGetPredictedBattleDamage(player)) {
                return 1;
            }
        }
        AI_STATE.substep++;
        return 0;
    case 2:
        if (Ov002_AiTryEffectsAndFlips(player)) {
            AI_STATE.substep = 0;
            return 0;
        }
        AI_STATE.substep++;
        return 0;
    case 3:
        if (Ov002_AiTryMainPhaseOneCards(player)) {
            AI_STATE.substep = 0;
            return 0;
        }
        AI_STATE.substep++;
        return 0;
    case 4:
        if (!Ov002_AiCanAffordChainEnergy(player) || ((*(unsigned int *)(data_ov002_022cf1a8 +
                (player & 1) * sizeof(Ov002Player)) >> 17) & 1) || (!func_ov002_021c9d34(player) &&
                !func_ov002_021c9bb4(player))) {
            AI_STATE.substep++;
            return 0;
        }
        handIndex = Ov002_AiPickMonsterToSummonOrSet(player, &set);
        if (handIndex >= 0 && set == 0) {
            result = Ov002_AiStartSummonOrFlipTribute(player, handIndex, 0);
            if (result == 0) {
                return 0;
            }
            if (result > 0) {
                AI_STATE.substep = 1;
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
