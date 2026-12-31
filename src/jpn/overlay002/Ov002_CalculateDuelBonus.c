#include "../game/ov002_turn.h"

/* The entries are Ov002DuelBonus of ov002_duel_tables.h. Their two members have their own symbols in
 * the table, so each is read through its own here. */
extern short gOv002_DuelBonuses[];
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
    if (count >= gOv002_DuelBonuses[bonus * 2]) {
        factor = gOv002_DuelBonusTable_Factor[bonus * 2];
        factor = factor > 0 ? count * factor : count / - factor;
        return factor;
    }
    return 0;
}
