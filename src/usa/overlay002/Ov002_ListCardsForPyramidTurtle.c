#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int func_ov002_021ca360(int a,int b);
extern void Ov002_AddToCardList(int player,int area,int sourceIndex);

void Ov002_ListCardsForPyramidTurtle(int player, int card, int unused2) {
 int side=player&1;
 unsigned i=0;
 int id;
 Ov002CardWord *p;
 if (data_ov002_022cf08c.players[side].deckCount>i) {
  p=data_ov002_022cf08c.players[side].deck;
  do {
   id=p->id;
   if (Card_IsMonster(id)!=0 && Card_GetDefenceOrUnknown(id)<=0x7d0 && Card_GetType(id)==Card_GetType(card) && func_ov002_021ca360(player,id)!=0) {
    if (Ov002_SlotHasEffectValue(player,PLAYER_EFFECTS,0x12a1,p->index*2+p->player)==0) {
     Ov002_AddToCardList(player,DECK,i);
    }
   }
   i++;
   p++;
  } while(i<data_ov002_022cf08c.players[side].deckCount);
 }
}
