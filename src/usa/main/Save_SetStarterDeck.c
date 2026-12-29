#include "../game/card_properties.h"
#include "../game/deck.h"
#include "../game/save_io.h"
#include "../game/save.h"
#include "../game/card_data.h"
#include <runtime/string.h>

extern char gDefaultDeckPath[];
struct CardFiles;

void Save_SetStarterDeck(void) {
    CardFiles gameText;
    unsigned int i;
    DeckCards *deck;

    CardData_SetWork(&gameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Deck_Load(&gSave.namedDeck.deck, gDefaultDeckPath);
    strcpy(gSave.namedDeck.name, GameText_Get(0x29));
    deck = &gSave.namedDeck.deck;
    gSave.namedDeck.language = gSave.language;
    for (i = 0; i < deck->count; i++) {
        Card_Give(deck->cards[i], 1);
    }
    GameText_Free();
    CardData_Free();
}
