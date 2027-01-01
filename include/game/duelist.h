#ifndef GAME_DUELIST_H_
#define GAME_DUELIST_H_

#include "game/system_work.h"

/* Duelist placement, decks, meetings and rewards. */

/* Duelists are numbered from 1. DUELIST_RARE is on the map only when Area_GetRareDuelistChance
 * lets it, and gives a card at every meeting. */
enum { DUELIST_RARE = 47, DUELIST_LAST = 95 };

extern int Area_GetDuelistCountLimit(int x);
extern unsigned int Area_GetRareDuelistChance(void);
extern unsigned int Area_GetSpecialDuelistChance(void);
extern void Area_PlaceDuelists(int area);
extern void Duelist_AddToRecord(int duelist, int result, int change);
extern int Duelist_CanRollPlaceReveal(int duelist);
extern int Duelist_ChooseDeck(int duelist, int unused);
extern void Duelist_CountDuel(int duelist);
extern u32 Duelist_GetArea(int duelist);
extern int Duelist_GetBaseRecipeChance(int duelist);
extern int Duelist_GetCardGiftChance(int duelist);
extern int Duelist_GetClosetItemChance(int duelist);
extern int Duelist_GetDeckChapterTier(int chapter);
extern int Duelist_GetDuelCount(int duelist);
extern unsigned int Duelist_GetUngivenClosetItemMask(int duelist);
extern char *Duelist_GetNameVariant(int duelist, int shortName);
extern int Duelist_GetPlaceRevealChance(int duelist);
extern int Duelist_GetRecipeRewardChance(int duelist);
extern DuelistState *Duelist_GetState(int duelist);
extern void Duelist_GiveCard(StoryRequest *reward, int duelist);
extern void Duelist_GiveClosetItem(int duelist, int choice);
extern int Duelist_HasReceivedRecipe(int duelist);
extern int Duelist_IsFirstMeeting(int duelist);
extern int Duelist_IsPlaceVisible(int duelist);
extern int Duelist_IsValid(int duelist);
extern int Duelist_ListClosetItems(int duelist, unsigned char *items);
extern int Duelist_PickCard(int duelist);
extern int Duelist_PickCardOfKind(int duelist, int kind);
extern void Duelist_SetMet(int duelist, int met);
extern void Duelist_SetPlaceVisible(int duelist, int value);
extern void Duelist_SetPosition(int duelist, int x, int y);
extern void Duelist_SetRecipeReceived(int duelist, unsigned int value);

#endif /* GAME_DUELIST_H_ */
