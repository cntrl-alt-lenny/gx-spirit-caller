#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSpellsAndTraps(int);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_AiCountPrioritySpellsAndTraps(int player);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiShouldClearBackRows(Ov002Effect *effect) {
    int opposingCount;

    opposingCount = Ov002_CountSpellsAndTraps(1 - effect->player);
    if (opposingCount == 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(effect->player, FUTURE_FUSION, -1) != 0) {
        return 0;
    }
    {
        int otherPriority = Ov002_AiCountPrioritySpellsAndTraps(1 - effect->player);
        int ownPriority = Ov002_AiCountPrioritySpellsAndTraps(effect->player);
        if (otherPriority > ownPriority) {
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
    if (Ov002_CountActiveCards(GRAVITY_BIND) == 0 &&
            Ov002_CountActiveCards(LEVEL_LIMIT_AREA_B) == 0) {
        goto ret_zero;
    }
    {
        int score = Ov002_AiGetHighestEligibleAttack(effect->player, -1, 0);
        int player = effect->player;
        int other = (1 - player) & 1;
        int opponentLife = *(int *)((char *)&DUEL + other * (int)sizeof(Ov002Player));
        if (score < opponentLife && score < 2400) {
            goto ret_zero;
        }
        if (Ov002_AiCompareBoards(player) > 0) {
            return 1;
        }
    }
ret_zero:
    return 0;
}
