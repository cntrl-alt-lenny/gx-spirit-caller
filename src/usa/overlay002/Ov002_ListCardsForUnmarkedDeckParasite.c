#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForUnmarkedDeckParasite(int player, int unusedCard, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *card;

    if (DUEL.players[player & 1].deckCount <= i) {
        return;
    }
    card = DUEL.players[player & 1].deck;
    do {
        if (card->id == PARASITE_PARACIDE) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY_AT(card))
                    == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
        card++;
    } while (i < DUEL.players[player & 1].deckCount);
}
