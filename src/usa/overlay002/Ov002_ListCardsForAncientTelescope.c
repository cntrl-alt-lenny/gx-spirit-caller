#include "../game/ov002_effect_steps.h"

/* Up to five cards from the top of the other player's Deck. */
void Ov002_ListCardsForAncientTelescope(int player, int unusedEffectId, int unusedFilter) {
    int i = 0;
    int opponent = 1 - player;
    Ov002Player *row = &DUEL.players[opponent & 1];

    for (; (u32)i < row->deckCount && i < 5; i++) {
        Ov002_AddToCardList(opponent, DECK, i);
    }
}
