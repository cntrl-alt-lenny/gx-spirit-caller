#ifndef GAME_OV002_EFFECT_CHOICES_H_
#define GAME_OV002_EFFECT_CHOICES_H_

#include "ov002_list.h"
#include "game/ov002_effect_cards.h"

enum { RESOLVE_BEGIN = 0x80 }; /* first value supplied by Ov002_ResolveChain */

int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_ListCards(int player, int card, int filter);
void Ov002_OpenCardList(int player, int mode, int card, int filter);
void Ov002_AddToCardList(int player, int area, int sourceIndex);
Ov002CardWord *Ov002_GetChosenListCard(void);
int Ov002_GetChosenListArea(void);
struct Ov002Effect;
int Ov002_CanActivateEffect(struct Ov002Effect *effect, struct Ov002Effect *context);
int Ov002_GetSlotCardId(int player, int slot);
void Ov002_ShowPrompt(int player, int text);

#endif /* GAME_OV002_EFFECT_CHOICES_H_ */
