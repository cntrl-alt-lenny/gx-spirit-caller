/* Move cards between the hand, decks, graveyard and removed cards. */
#ifndef GAME_OV002_PILES_H_
#define GAME_OV002_PILES_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

int Ov002_AddDeckCardToHand(int player, void *card);
int Ov002_DeleteRemovedCardAt(u32 player, u32 index);
void Ov002_DestroyDeckCard(int player, int index, int opposing);
void Ov002_DestroyExtraDeckCard(int player, int index, int opposing);
void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
int Ov002_QueueEffectDraw(int player, int count);
int Ov002_GetGraveEffectSides(Ov002Effect *effect);
int Ov002_MoveDeckTopToHand(int player);
void Ov002_MoveGraveCopyToEnd(int player, int copy);
void Ov002_MoveRemovedCopyToEnd(int player, u16 copy);
int Ov002_PlaceDeckCardByName(int player, int cardId, int slot);
void Ov002_RemoveDeckTopFromPlay(int player, int count, int opposingEffect);
int Ov002_RemoveGraveCardAt(int player, int graveIndex);
/* Fusion Monsters return to the Fusion Deck instead of the hand. */
int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
void Ov002_ReverseDeck(int player);
void Ov002_SendDeckCardsToGraveOrRemoveByName(int player, int id, int all, int flag);
void Ov002_SendDeckTopToGrave(int player, int count, int opposingEffect);
void Ov002_SendHandCardToGrave(int player, void *card, int flags);
int Ov002_SendMarkedMonstersToGrave12FB(void);
int Ov002_ShuffleClosedHand(int player);
void Ov002_ShuffleDeck(int player);
void Ov002_SwapDeckAndGrave(int player);
int Ov002_TakeDeckCardAt(int player, unsigned int index, int *out);
void Ov002_TributeHandCard(int player, int index, int flag);

#endif /* GAME_OV002_PILES_H_ */
