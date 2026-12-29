#ifndef GAME_CARD_STATS_H_
#define GAME_CARD_STATS_H_

#include "game/types.h"

extern void Card_ClearNewMarks(void);
extern int Card_FindByPassword(int password);
extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_GetDefence(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern u32 Card_GetIcon(int id);
extern u32 Card_GetLevel(int id);
/* Packs start at 1. Return zero for a card without a pack. */
extern u32 Card_GetPack(int id);
extern int Card_GetPasswordPrice(int card);
extern u16 Card_GetSortOrder(int id);
extern u32 Card_GetType(int id);
extern void Card_Give(int id, int count);
extern void Card_GiveWithData(int card, int count);
extern int Card_HasGenre(int card, int genre);
extern int Card_HasMark1(int card);
extern int Card_HasSameName(int first, int second);
extern void *Card_LoadSmallPicture(int id);
extern void *Card_LoadTexture128(int id);
extern void Card_SetDuelUseMark(int card, int enabled);
extern void Card_SetPasswordMark(int card, int enabled);

#endif /* GAME_CARD_STATS_H_ */
