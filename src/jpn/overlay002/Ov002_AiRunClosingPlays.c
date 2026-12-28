#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern Ov002AiRule gOv002_AiClosingPlayCards[];

extern int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule);
extern int Ov002_CountFreeSpellZones(int player);
extern int Ov002_CanSetSpellOrTrap(int player);
extern int Ov002_AiShouldUseHandCard(int player);
extern int Ov002_AiShouldSetBackRow(int player, int checkHand);
extern int Ov002_AiTrySetSpellOrTrap(int player);

int Ov002_AiRunClosingPlays(void) {
    int player = TURN.turnPlayer;
    unsigned int i;

    switch (AI_STATE.substep) {
    case 0:
        for (i = 0; i < 87; i++) {
            if (Ov002_AiTryActivateCard(player, &gOv002_AiClosingPlayCards[i]) != 0) {
                return 0;
            }
        }
        AI_STATE.substep++;
    case 1:
        if (Ov002_CountFreeSpellZones(player) >= 2 && Ov002_CanSetSpellOrTrap(player) != 0 &&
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
