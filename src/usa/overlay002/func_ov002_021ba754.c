#include "../game/deck_cards.h"
#include "../game/ov002_field.h"

/* Fills a player's Deck and Fusion Deck and records the id of each copy. The index of the cards
 * counts from 1, so the first copy number is 2 or 3. */
void Ov002_InitPlayerDecks(int player, DeckCards *lists) {
    u32 i;
    u32 index = 1;

    DUEL.players[player & 1].deckCount = 0;
    for (i = 0; i < lists->count; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].deck[i];

        card->id = lists->cards[i];
        card->player = player;
        card->index = index++;
        DUEL.records[COPY_AT(card)].id = lists->cards[i];
        DUEL.players[player & 1].deckCount++;
    }
    DUEL.players[player & 1].extraCount = 0;
    for (i = 0; i < lists->fusionCount; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].extra[i];

        card->id = lists->fusion[i];
        card->player = player;
        card->index = index++;
        DUEL.records[COPY_AT(card)].id = lists->fusion[i];
        DUEL.players[player & 1].extraCount++;
    }
    DUEL.players[player & 1].lastIndex = index - 1;
    DUEL.players[player & 1].nextIndex = index;
}
