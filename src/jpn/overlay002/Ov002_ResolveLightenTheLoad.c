#include "../game/ov002_duel.h"

struct Node { u16 id; u16 owner:1; u16 pad:13; u16 side:1; u16 rest:1; };
extern char data_ov002_022ce1a8[];

extern int data_ov002_022cd664[];

extern int func_ov002_022106c4(int a,int b,int c);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern void Ov002_AiPickTarget(int player,int id,int (*callback)(int,int,int));
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0,int arg1);
extern void Ov002_QueueMoveCopyHandToDeck(int player,int index,unsigned int flag);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_QueueSetPlayerFlag(int arg0,int arg1,int arg2);
extern int Ov002_DrawCards(int a, int b);
int Ov002_ResolveLightenTheLoad(struct Node *self) {
 int player = self->owner ^ self->side;
 unsigned i;
 switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
 case 0x80:
  i=0;
  if (i<data_ov002_022cf08c.players[player & 1].handCount) {
   do {
   if (Ov002_ListCards(player,self->id,i)) return 0x7f;
    i++;
   } while (i<data_ov002_022cf08c.players[player & 1].handCount);
  }
  return 0;
 case 0x7f:
  if (data_ov002_022cd664[player]==1) {
   Ov002_AiPickTarget(player,self->id,func_ov002_022106c4);
  } else {
   func_ov002_021ae320(player,0x1f);
   func_ov002_02259204((int)func_ov002_022106c4);
  }
  return 0x7e;
 case 0x7e:
  if (!Ov002_IsTargetPicked()) return 0x7f;
  *(int *)(data_ov002_022ce1a8+0x5ac)=data_ov002_022cf08c.selectedIndex;
  return 0x7d;
 case 0x7d:
  {
   int index=*(int *)(data_ov002_022ce1a8+0x5ac);
   Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].hand[index];
   int value=card->index*2+card->player;
   Ov002_QueueShowHandCard(player,value);
   Ov002_QueueMoveCopyHandToDeck(player,index,1);
   Ov002_QueueDeckShuffle(value & 1);
   return 0x7c;
  }
 case 0x7c:
  Ov002_QueueSetPlayerFlag(player,2,0);
  Ov002_DrawCards(player,1);
  return 0;
 }
 return 0;
}
