#ifndef GAME_DECK_H_
#define GAME_DECK_H_

#include "scene2d.h"
#include "game/named_deck.h"

enum { DECK_COUNT = 145, DECK_NAME_BASE = 0x8ca };
typedef struct {
    const char *path;
    u16 person, name, level, unk0a;
} DeckInfo;
extern const DeckInfo gDeckRecords[DECK_COUNT];

extern char *Deck_GetName(int index);
extern int Deck_Load(DeckCards *deck, const char *path);
extern int Deck_ChooseForPerson(int person, int phase, int chapter, int part, int firstOnly);
extern int Deck_RemoveMissingCards(DeckCards *deck);
extern int Duelist_GetForPerson(int person);
extern u32 Save_IsGameCleared(void);

extern s8 gSharedState_DeckLanguages[];           /* gSharedState.deckNameLanguages */
extern char gSharedState_DeckNames[][26];     /* gSharedState.deckNames */
extern DeckCards gDuelDecks[];    /* gSharedState.decks */
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);   /* copy the deck */

#endif /* GAME_DECK_H_ */
