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
