#ifndef GAME_DECK_CARDS_H_
#define GAME_DECK_CARDS_H_

#include "game/types.h"

/* Deck_Load reads the fusion cards before the side deck. In memory they come last. */
typedef struct DeckCards {
    u32 count, sideCount, fusionCount;
    u16 cards[80], side[15], fusion[31];
} DeckCards;                        /* 0x108 bytes */

extern DeckCards gDuelDecks[2];    /* gSharedState.decks */

#endif /* GAME_DECK_CARDS_H_ */
