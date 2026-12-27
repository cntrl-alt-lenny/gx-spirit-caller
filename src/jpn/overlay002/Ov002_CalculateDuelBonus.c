#include "../game/ov002_turn.h"

extern short data_ov002_022ca48c[];
extern short data_ov002_022ca48e[];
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
    if (count >= data_ov002_022ca48c[bonus * 2]) {
        factor = data_ov002_022ca48e[bonus * 2];
        factor = factor > 0 ? count * factor : count / - factor;
        return factor;
    }
    return 0;
}
