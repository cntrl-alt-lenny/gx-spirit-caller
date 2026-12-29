/* Find and count cards in the hand, decks and other areas. */
#ifndef GAME_OV002_CARD_SEARCH_H_
#define GAME_OV002_CARD_SEARCH_H_

#include "ov002_card_word.h"

int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
u32 Ov002_CountCardsInArea(u32 side, int kind);
int Ov002_CountInDeck(int player, int cardId);
s32 Ov002_CountInDeckByType(u32 player, u32 type);
s32 Ov002_CountInExtraDeck(s32 side, s32 id);
int Ov002_CountInGraveByExactId(int side, u32 id);
int Ov002_CountInGraveByAttribute(int player, int attribute);
int Ov002_CountInGraveByType(int player, int type);
int Ov002_CountInGraveWhere(int player, int (*test)(int id));
int Ov002_CountInHand(int player, int cardId);
int Ov002_CountInHandAtOrAboveLevel(int player, int level);
int Ov002_CountInHandByType(int player, int type);
int Ov002_CountMonstersInDeck(int player);
int Ov002_CountMonstersInGrave(int player);
int Ov002_CountMonstersInHand(int player);
int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
int Ov002_CountRemovedByType(u32 player, u32 type);
int Ov002_CountRemovedMonstersExceptValue80(int player);
int Ov002_CountSpellsInGraveByIcon(int player, int icon);
int Ov002_CountTrapsInGraveByIcon(int player, int icon);
int Ov002_CountUnusedInGrave(int side, u32 id);
int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int cardId);
u32 Ov002_FindCard(u32 copy);
int Ov002_FindCopyByCardId(int a, u32 b);
s32 Ov002_FindInDeck(s32 side, s32 copy);
/* The ByName functions compare cards with Card_HasSameName. */
int Ov002_FindInDeckByName(int player, int id);
s32 Ov002_FindInExtraDeck(s32 side, s32 copy);
int Ov002_FindInExtraDeckByName(int player, int cardId);
int Ov002_FindInGrave(int player, int copy);
int Ov002_FindInHand(int player, u32 copy);
int Ov002_FindInHandByName(int player, int cardId);
s32 Ov002_FindInRemoved(u32 player, u32 copy);
int Ov002_FindLastInGraveByName(int player, int cardId);
int Ov002_FindSpellInHand(int player);
int Ov002_GetGravePositionByWord(int player, Ov002CardWord *card);
int Ov002_GetHandCardLevel(int side, int copy);
int Ov002_GetPileCount(int player, int area);
int Ov002_HasExodiaInHand(int player);
int Ov002_IsHandOpen(int a0);
int Ov002_ShouldOpenHand(int player);

#endif /* GAME_OV002_CARD_SEARCH_H_ */
