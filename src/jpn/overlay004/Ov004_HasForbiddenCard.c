#include "../game/ov004_core.h"

/* Is there a card in the deck of which a deck may have none? */
int Ov004_HasForbiddenCard(void) {
    Deck *deck = &data_02105988;
    u32 i;

    for (i = 0; i < deck->count; i++) {
        if (Card_GetDeckLimit(deck->cards[i]) == 0) {
            return 1;
        }
    }
    for (i = 0; i < deck->sideCount; i++) {
        if (Card_GetDeckLimit(deck->sideCards[i]) == 0) {
            return 1;
        }
    }
    for (i = 0; i < deck->extraCount; i++) {
        if (Card_GetDeckLimit(deck->extraCards[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
