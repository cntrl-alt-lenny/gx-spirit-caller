#include "../game/ov002_effect_steps.h"

/* Lists the top card of the opponent's deck, if there is one. */
void Ov002_ListCardsForOpponentDeckTop(int player, int unusedEffectId, int unusedFilter) {
    int opponent = 1 - player;

    if (gOv002_Duel.players[opponent & 1].deckCount == 0) {
        return;
    }
    Ov002_AddToCardList(opponent, DECK, 0);
}
