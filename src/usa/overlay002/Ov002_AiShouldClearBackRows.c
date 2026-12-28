#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSpellsAndTraps(int player);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_AiCountPrioritySpellsAndTraps(int player);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode);
extern int Ov002_AiCompareBoards(int player);

/* For Heavy Storm and A Wingbeat of Giant Dragon: clear when the opponent has more priority cards,
 * or has at least two cards and more than the player. Failing that, an active Gravity Bind or Level
 * Limit - Area B is a reason if the Battle Phase can still be entered, the player's attack is strong and
 * its board compares better. Never with an own active Future Fusion or no card to clear on the other
 * side. */
int Ov002_AiShouldClearBackRows(Ov002Effect *effect) {
    int opposingCount = Ov002_CountSpellsAndTraps(1 - effect->player);

    if (opposingCount == 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(effect->player, FUTURE_FUSION, -1) != 0) {
        return 0;
    }
    {
        int opposingPriority = Ov002_AiCountPrioritySpellsAndTraps(1 - effect->player);
        int ownPriority = Ov002_AiCountPrioritySpellsAndTraps(effect->player);

        if (opposingPriority > ownPriority) {
            return 1;
        }
    }
    if (opposingCount >= 2) {
        if (opposingCount > Ov002_CountSpellsAndTraps(effect->player)) {
            return 1;
        }
    }
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(GRAVITY_BIND) != 0 ||
            Ov002_CountActiveCards(LEVEL_LIMIT_AREA_B) != 0) {
        int attack = Ov002_AiGetHighestEligibleAttack(effect->player, -1, 0);
        int player = effect->player;

        if (attack >= DUEL.players[(1 - player) & 1].lifePoints || attack >= 2400) {
            if (Ov002_AiCompareBoards(player) > 0) {
                return 1;
            }
        }
    }
    return 0;
}
