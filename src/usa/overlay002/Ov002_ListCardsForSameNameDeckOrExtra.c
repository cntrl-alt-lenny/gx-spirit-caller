#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Lists the cards with the same name as cardId in the player's deck and Extra Deck. In the deck, a
 * copy recorded in the player's effects for Parasite Paracide is left out. */
void Ov002_ListCardsForSameNameDeckOrExtra(int player, int unusedEffectId, int cardId) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].deck[i];

        if (Card_HasSameName(cardId, card->id) != 0) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                    COPY_AT(card)) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
    }
    for (i = 0; i < DUEL.players[player & 1].extraCount; i++) {
        if (Card_HasSameName(cardId, DUEL.players[player & 1].extra[i].id) != 0) {
            Ov002_AddToCardList(player, EXTRA_DECK, i);
        }
    }
}
