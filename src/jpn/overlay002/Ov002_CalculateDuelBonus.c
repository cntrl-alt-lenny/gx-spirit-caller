#include "../game/ov002_turn.h"

extern short gOv002_DuelBonusThresholds[];
extern short gOv002_DuelBonusTable_Factor[];
extern int Ov002_GetDuelBonusCount(int bonus);

int Ov002_CalculateDuelBonus(int bonus) {
    int count;
    int factor;

    switch (TURN.winner) {
    case 1:
        if (TURN.duelKind == 3 && bonus > 0) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (bonus > 5) {
            return 0;
        }
        break;
    }
    count = Ov002_GetDuelBonusCount(bonus);
    if (count >= gOv002_DuelBonusThresholds[bonus * 2]) {
        factor = gOv002_DuelBonusTable_Factor[bonus * 2];
        factor = factor > 0 ? count * factor : count / - factor;
        return factor;
    }
    return 0;
}
