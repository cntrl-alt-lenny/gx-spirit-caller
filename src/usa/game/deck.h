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

extern int Deck_GetCount(void);
extern const char *Deck_GetFile(int index);
extern u32 Deck_GetLevel(int index);
extern void Deck_MakeRandom(DeckCards *deck, u32 seed);
extern void Pack_DrawRarities(int pack);
extern unsigned char Pack_GetPercent(int pack);
extern int Pack_TakeNewMark(int pack);
extern void Pack_UpdateState(int pack);
extern const char *Recipe_GetDeckFile(int recipe);
extern char *Recipe_GetDeckName(int recipe);
extern unsigned int Recipe_GetNumberOfPerson(int person);
extern int Recipe_IsAvailable(int group, int index);
extern void Recipe_SetAvailable(int group, int index, int available);
extern int Recipe_UnlockOfDuelist(int duelist);

#endif /* GAME_DECK_H_ */
