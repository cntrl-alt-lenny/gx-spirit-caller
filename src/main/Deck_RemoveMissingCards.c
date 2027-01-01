#include "game/deck.h"

#include "game/card_data.h"

/* Empties the slots of cards the player does not own, and of copies beyond the owned number
 * (main and side deck count together). Returns the percentage of cards left, at least 1 if any
 * is. */
int Deck_RemoveMissingCards(DeckCards *deck) {
    u32 sideCount = deck->sideCount;
    u32 mainAndFusion = deck->count + deck->fusionCount;
    u32 remaining = sideCount + mainAndFusion;
    u32 i, j;
    int card, owned, copies;
    int sideCard;
    u32 k;
    int fusionCard;
    u32 l;

    Save_IsGameCleared();       /* result unused */
    for (i = 0; i < deck->count; i++) {
        card = deck->cards[i];
        if (card != 0) {
            owned = Card_GetOwnedCount(card);
            copies = 1;
            if (owned < 1) {
                deck->cards[i] = 0;
                remaining--;
            }
            for (j = i + 1; j < deck->count; j++) {
                if (card == deck->cards[j]) {
                    copies++;
                    if (copies > owned) {
                        deck->cards[j] = 0;
                        remaining--;
                    }
                }
            }
            for (j = 0; j < deck->sideCount; j++) {
                if (card == deck->side[j]) {
                    copies++;
                    if (copies > owned) {
                        deck->side[j] = 0;
                        remaining--;
                    }
                }
            }
        }
    }
    for (k = 0; k < deck->sideCount; k++) {
        sideCard = deck->side[k];
        if (sideCard != 0) {
            owned = Card_GetOwnedCount(sideCard);
            copies = 1;
            if (owned < 1) {
                deck->side[k] = 0;
                remaining--;
            }
            for (j = k + 1; j < deck->sideCount; j++) {
                if (sideCard == deck->side[j]) {
                    copies++;
                    if (copies > owned) {
                        deck->side[j] = 0;
                        remaining--;
                    }
                }
            }
        }
    }
    for (l = 0; l < deck->fusionCount; l++) {
        fusionCard = deck->fusion[l];
        if (fusionCard != 0) {
            owned = Card_GetOwnedCount(fusionCard);
            copies = 1;
            if (owned < 1) {
                deck->fusion[l] = 0;
                remaining--;
            }
            for (j = l + 1; j < deck->fusionCount; j++) {
                if (fusionCard == deck->fusion[j]) {
                    copies++;
                    if (copies > owned) {
                        deck->fusion[j] = 0;
                        remaining--;
                    }
                }
            }
        }
    }
    if (remaining != 0) {
        if ((int)(remaining * 100) / (int)(sideCount + mainAndFusion) == 0) {
            return 1;
        }
    }
    return (int)(remaining * 100) / (int)(sideCount + mainAndFusion);
}
