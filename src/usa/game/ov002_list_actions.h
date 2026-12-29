/* Build, open and select cards from a duel card list. */
#ifndef GAME_OV002_LIST_ACTIONS_H_
#define GAME_OV002_LIST_ACTIONS_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

#ifdef __cplusplus
extern "C" {
#endif

void Ov002_AddToCardList(int player, int area, int sourceIndex);
int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_GetCardListCount(void);
int Ov002_GetChosenListArea(void);
Ov002CardWord *Ov002_GetChosenListCard(void);
Ov002CardWord *Ov002_GetListCard(int index);
unsigned int Ov002_GetListCardArea(int index);
Ov002CardWord *Ov002_GetListCardByOrder(int order);
int Ov002_GetListCardDisplayFlags(int index);
int Ov002_GetListSelectionLimit(void);
int Ov002_GetListSelectionOrder(int index);
int Ov002_GetOwnListableHandAction(int a, int b, int c);
int Ov002_GetVisibleListCardId(int index);
int Ov002_ListCards(int player, int card, int filter);
void Ov002_OpenCardList(int player, int mode, int card, int filter);
void Ov002_RemoveListSelection(int removedOrder);
void Ov002_SelectListCardByOrder(int order);
void Ov002_SetChosenListIndex(int index);
void Ov002_SetListSelectionOrder(int index, int order);

#ifdef __cplusplus
}
#endif

#endif /* GAME_OV002_LIST_ACTIONS_H_ */
