#include "../game/ov002_effect_steps.h"

extern int gOv002_Duel_DeckCount[];

/* Lists the top card of the opponent's deck, if there is one. */
void Ov002_ListCardsForOpponentDeckTop(int player, int unusedEffectId, int unusedFilter) {
    int opponent = 1 - player;

    if (*(int *)((char *)gOv002_Duel_DeckCount +
                (opponent & 1) * (int)sizeof(Ov002Player)) == 0) {
        return;
    }
    Ov002_AddToCardList(opponent, DECK, 0);
}
