#include "../game/ov002_ai.h"

extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_AiAtRiskOfLethalAttack(int player);
extern int Ov002_CountMonsters(int player);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiShouldClearBothMonsterRows(Ov002Effect *effect) {
    unsigned int side = effect->player;

    if ((*(unsigned int *)(gOv002_Duel_PlayerFlags + (side & 1) * (int)sizeof(Ov002Player)) >> 17) &
            1) {
        return 0;
    }
    if (Ov002_CountFittingSlotsOf(effect, 1 - side) == 0) {
        return 0;
    }
    if (Ov002_AiAtRiskOfLethalAttack(effect->player) != 0) {
        return 1;
    }
    if (Ov002_CountMonsters(effect->player) == 0) {
        if (Ov002_CountMonsters(1 - effect->player) >= 2) {
            return 1;
        }
    }
    return Ov002_AiCompareBoards(effect->player) < -2;
}
