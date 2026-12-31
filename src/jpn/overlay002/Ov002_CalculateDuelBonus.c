/* Four factors of the table differ from the European version: rows 0, 24, 71 and 72. */
#include "../game/ov002_duel_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_rewards.h"

int Ov002_CalculateDuelBonus(int bonus) {
    int count;
    int factor;

    switch (TURN.winner) {
    case WIN_LOCAL:
        if (TURN.duelKind == PUZZLE_DUEL && bonus > 0) {
            return 0;
        }
        break;
    case WIN_OTHER:
    case WIN_DRAW:
        if (bonus > 5) {
            return 0;
        }
        break;
    }
    count = Ov002_GetDuelBonusCount(bonus);
    if (count >= gOv002_DuelBonuses[bonus].threshold) {
        factor = gOv002_DuelBonuses[bonus].factor;
        factor = factor > 0 ? count * factor : count / - factor;
        return factor;
    }
    return 0;
}

const Ov002DuelBonus gOv002_DuelBonuses[] = {
    { 0, 100 },
    { 0, 1 },
    { 0, 10 },
    { 0, 30 },
    { 0, 30 },
    { 0, 10 },
    { 0, 100 },
    { 0, 1 },
    { 0, 10 },
    { 0, 10 },
    { 0, 50 },
    { 0, 100 },
    { 0, 10 },
    { 0, 50 },
    { 0, 50 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 30 },
    { 0, 10 },
    { 0, 5 },
    { 0, 10 },
    { 0, 10 },
    { 0, 50 },
    { 0, 5 },
    { 0, 10 },
    { 0, 57 },
    { 0, 10 },
    { 0, 50 },
    { 10, 1 },
    { 10, 1 },
    { 0, 5 },
    { 0, 5 },
    { 0, 3 },
    { 0, 5 },
    { 0, 3 },
    { 0, 3 },
    { 3, 2 },
    { 3000, -1000 },
    { 3000, -500 },
    { 5000, -500 },
    { 1000, -500 },
    { 0, 10 },
    { 0, 5 },
    { 0, 10 },
    { 8, 2 },
    { 8, 2 },
    { 5, 2 },
    { 5, 2 },
    { 5, 2 },
    { 5, 2 },
    { 3, 7 },
    { 5, 2 },
    { 3, 3 },
    { 0, 2 },
    { 0, 5 },
    { 0, 5 },
    { 0, 30 },
    { 0, 50 },
    { 0, 10 },
    { 0, 50 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 30 },
    { 0, 30 },
    { 0, 20 },
    { 0, 30 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 10 },
    { 0, 20 },
    { 0, 50 },
    { 0, 10 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 10 },
    { 0, 20 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 30 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 30 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 20 },
    { 0, 50 },
};
