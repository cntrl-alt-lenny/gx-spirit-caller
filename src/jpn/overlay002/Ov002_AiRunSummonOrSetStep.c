#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern char data_ov002_022cf1a8[];
extern int Ov002_AiCanAffordChainEnergy(int player);
extern int func_ov002_021c9d34(int a);
extern int func_ov002_021c9bb4(int arg0);
extern int Ov002_AiPickMonsterToSummonOrSet(int player, int *setMonster);
extern int Ov002_AiStartSummonOrFlipTribute(int player, int handIndex, int setMonster);

int Ov002_AiRunSummonOrSetStep(void) {
    int player = TURN.turnPlayer;
    int set;
    int handIndex;

    switch (AI_STATE.substep) {
    case 0:
        if (!Ov002_AiCanAffordChainEnergy(player) || ((*(unsigned int *)(data_ov002_022cf1a8 +
                (player & 1) * sizeof(Ov002Player)) >> 17) & 1) || (!func_ov002_021c9d34(player) &&
                !func_ov002_021c9bb4(player))) {
            AI_STATE.substep++;
            return 0;
        }
        handIndex = Ov002_AiPickMonsterToSummonOrSet(player, &set);
        if (handIndex > -1) {
            if (Ov002_AiStartSummonOrFlipTribute(player, handIndex, set)) {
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
