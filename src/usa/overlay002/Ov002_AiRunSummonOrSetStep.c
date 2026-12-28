#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_AiCanAffordChainEnergy(int player);
extern int Ov002_IsNormalSummonAllowed(int player);
extern int Ov002_CanSetMonster(int player);
extern int Ov002_AiPickMonsterToSummonOrSet(int player, int *setMonster);
extern int Ov002_AiStartSummonOrFlipTribute(int player, int handIndex, int setMonster);

/* The computer's one Normal Summon or Set. Returns 1 once the step is over. */
int Ov002_AiRunSummonOrSetStep(void) {
    int player = TURN.turnPlayer;
    int setMonster;
    int handIndex;

    switch (AI_STATE.substep) {
    case 0:
        if (!Ov002_AiCanAffordChainEnergy(player) ||
                ((SLOT(player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1) ||
                (!Ov002_IsNormalSummonAllowed(player) && !Ov002_CanSetMonster(player))) {
            AI_STATE.substep++;
            return 0;
        }
        handIndex = Ov002_AiPickMonsterToSummonOrSet(player, &setMonster);
        if (handIndex > -1) {
            if (Ov002_AiStartSummonOrFlipTribute(player, handIndex, setMonster)) {
                AI_STATE.substep++;
            }
            return 0;
        }
        AI_STATE.substep++;
        return 0;
    default:
        return 1;
    }
}
