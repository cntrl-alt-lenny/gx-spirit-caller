#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern Ov002AiRule data_ov002_022c9140[];

extern int Ov002_AiTryActivateCard(int player, Ov002AiRule *rule);
extern int Ov002_CountFreeSpellZones(int);
extern int func_ov002_021c9b68(int);
extern int Ov002_AiShouldUseHandCard(int player);
extern int Ov002_AiShouldSetBackRow(int player, int checkHand);
extern int Ov002_AiTrySetSpellOrTrap(int player);

int Ov002_AiRunClosingPlays(void) {
    int player = TURN.turnPlayer;
    unsigned int i;

    switch (AI_STATE.substep) {
    case 0:
        for (i = 0; i < 87; i++) {
            if (Ov002_AiTryActivateCard(player, &data_ov002_022c9140[i]) != 0) {
                return 0;
            }
        }
        AI_STATE.substep++;
    case 1:
        if (Ov002_CountFreeSpellZones(player) >= 2 && func_ov002_021c9b68(player) != 0 &&
                Ov002_AiShouldUseHandCard(player) != 0 && Ov002_AiShouldSetBackRow(player,
                1) != 0) {
            if (Ov002_AiTrySetSpellOrTrap(player) != 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
