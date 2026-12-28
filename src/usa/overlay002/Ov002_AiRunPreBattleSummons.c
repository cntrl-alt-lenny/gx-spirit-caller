#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

#define SUMMON_USED(player) \
    ((SLOT(player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1)

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CanSetMonster(int player);
extern int Ov002_IsNormalSummonAllowed(int player);
extern int Ov002_AiCanAffordChainEnergy(int player);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiGetPredictedBattleDamage(int player);
extern int Ov002_AiPickSummonForBattle(int player, int tributeFilter);
extern int Ov002_AiPickMonsterToSummonOrSet(int player, int *setMonster);
extern int Ov002_AiTryMainPhaseOneCards(int player);
extern int Ov002_AiTryEffectsAndFlips(int player);
extern int Ov002_AiStartSummonOrFlipTribute(int player, int handIndex, int setMonster);
extern int Ov002_AiTryPriorityNormalSummon(int player);

/* Summon for the coming battle, then try effects and cards. Returns 1 when finished. */
int Ov002_AiRunPreBattleSummons(void) {
    int player = TURN.turnPlayer;
    int setMonster;
    int handIndex;
    int result;

    switch (AI_STATE.substep) {
    case 0:
        AI_STATE.predictionReady = 0;
        if (TURN.turnCount == 0) {
            return 1;
        }
        if (SUMMON_USED(player) || !Ov002_AiCanAffordChainEnergy(player) ||
                (!Ov002_IsNormalSummonAllowed(player) && !Ov002_CanSetMonster(player)) ||
                Ov002_CountActiveCardsOf(1 - player, SWORDS_OF_REVEALING_LIGHT, -1) > 0) {
            AI_STATE.substep++;
            return 0;
        }
        if (Ov002_AiTryPriorityNormalSummon(player)) {
            return 0;
        }
        if (Ov002_IsNormalSummonAllowed(player)) {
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
        /* Good enough to battle now. */
        if (Ov002_AiCompareBoards(player) >= AI_EVEN) {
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
        if (!Ov002_AiCanAffordChainEnergy(player) || SUMMON_USED(player) ||
                (!Ov002_IsNormalSummonAllowed(player) && !Ov002_CanSetMonster(player))) {
            AI_STATE.substep++;
            return 0;
        }
        handIndex = Ov002_AiPickMonsterToSummonOrSet(player, &setMonster);
        if (handIndex >= 0 && setMonster == 0) {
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
