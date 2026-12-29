#include "../game/card_data.h"
#include <runtime/string.h>

#include "game/deck_cards.h"

/* This narrower view keeps the load of the card count after the language store. */
typedef struct {
    unsigned int pad0;
    u32 language : 3;
    u32 : 29;
    char pad8[0xaf8];
    u8 deckNameLanguage;
} StarterSave;
extern StarterSave gSave;
extern DeckCards gSave_DeckCards;
extern char gDefaultDeckPath[];
extern char gSave_DeckName[];
struct CardFiles;
extern int CardData_SetWork(struct CardFiles *files);
extern void CardData_Load(int language);
extern void GameText_Load(int unusedLanguage);
extern int Deck_Load(DeckCards *deck, const char *path);
extern char *GameText_Get(int id);
extern void Card_Give(int id, int count);
extern void GameText_Free(void);
extern void CardData_Free(void);

void Save_SetStarterDeck(void) {
    CardFiles gameText;
    unsigned int i;
    DeckCards *deck;

    CardData_SetWork(&gameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Deck_Load(&gSave_DeckCards, gDefaultDeckPath);
    strcpy(gSave_DeckName, GameText_Get(0x29));
    deck = &gSave_DeckCards;
    gSave.deckNameLanguage = gSave.language;
    for (i = 0; i < deck->count; i++) {
        Card_Give(deck->cards[i], 1);
    }
    GameText_Free();
    CardData_Free();
}
