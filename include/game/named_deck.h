#ifndef GAME_NAMED_DECK_H_
#define GAME_NAMED_DECK_H_

#include "deck_cards.h"

typedef struct NamedDeck {
    u8 language;
    char name[25];
    u8 pad1a[2];
    DeckCards deck;
} NamedDeck;                        /* 0x124 bytes, also used for recipes */

#endif
