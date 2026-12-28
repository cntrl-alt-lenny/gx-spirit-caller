#include "../game/ov002_effect_steps.h"

void Ov002_ListCardsForTopThreeDeckCards(int player, int unusedEffectId, int unusedFilter) {
    int i = 0;
    Ov002Player *row = &DUEL.players[player & 1];

    while ((u32)i < row->deckCount && i < 3) {
        Ov002_AddToCardList(player, DECK, i);
        i++;
    }
}
