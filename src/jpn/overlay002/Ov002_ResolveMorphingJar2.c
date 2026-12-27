#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 flag:1; u16 more:13; u16 unk; u16 count[4]; } Obj;
typedef struct { char pad[0x5a8]; int state, side, flags; } Global;
extern Global data_ov002_022ce1a8;

extern int data_ov002_022cdba8[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int func_ov002_021c97ac(int player,int area,int index);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca360(int arg0,int arg1);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void func_ov002_021d8750(unsigned player,unsigned mask);
extern int Ov002_ReturnSlotsToDeck(int a,int b);
extern void Ov002_QueueSendCardId(int player,int cardId);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227ab74(int player,Ov002CardWord *card,int faceUp,int position,
        u32 sourceAndFlags);
int Ov002_ResolveMorphingJar2(Obj *self) {
 int i,j,side,id;
 if (self->flag) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  self->count[0]=0; self->count[1]=0;
  for(i=0;i<2;i++) {
   for(j=0;j<5;j++) {
    Ov002CardWord *p = &data_ov002_022cf08c.players[i&1].slots[j].card;
    id=p->id;
    if(Card_IsMonster(id)!=0 && Card_IsToken(id)==0 && Card_IsFusion(id)==0) self->count[p->player]++;
   }
  }
  Ov002_ReturnSlotsToDeck((int)self,0x1f001f);
  for(i=0;i<2;i++) {
   side=data_ov002_022cf08c.turnPlayer^i;
   if(self->count[side]!=0) Ov002_QueueDeckShuffle(side);
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.side=data_ov002_022cf08c.turnPlayer;
  self->count[2]=0; self->count[3]=0;
  i=Ov002_CanSpecialSummon(0);
  data_ov002_022ce1a8.flags=i|(Ov002_CanSpecialSummon(1)<<1);
  func_ov002_021e2a4c();
  return 0x7e;
 case 0x7e: {
  Ov002Player *row;
  if(data_ov002_022cf08c.players[data_ov002_022ce1a8.side&1].deckCount!=0 && self->count[data_ov002_022ce1a8.side]!=0) {
   row=&data_ov002_022cf08c.players[data_ov002_022ce1a8.side&1];
   i=row->deck[0].player;
   id=row->deck[0].id;
   side=data_ov002_022ce1a8.side;
   Ov002_QueueSendCardId(side,id);
   if(func_ov002_021c97ac(side,DECK,0)==0) Ov002_QueueFlipDeckTopDisplay(side);
   Ov002_QueueShowTargetAtDeckTop(side);
   if(Card_IsMonster(id)!=0) {
    self->count[side]--;
    if((int)Card_GetLevel(id)<5 && func_ov002_021ca360(side,id)!=0 && Ov002_LacksPlayerEffect1A1B(side)!=0 && Ov002_CountFreeMonsterZones(i)>0 && ((data_ov002_022ce1a8.flags>>i)&1)) {
     Ov002_CopyCardWord(data_ov002_022cdba8,(const int *)row->deck);
     return 0x7d;
    }
   }
   return 0x7c;
  }
  return 0x7b;
 }
 case 0x7d: {
  Ov002CardWord *p=(Ov002CardWord *)data_ov002_022cdba8;
  i=p->player;
  id=p->id;
  func_ov002_0227ab74(i,p,Card_IsSpecialSummonOnly(id),1,0);
  self->count[i+2]|=1<<Ov002_FindFreeMonsterZone(i);
  return 0x7b;
 }
 case 0x7c:
  side=data_ov002_022ce1a8.side;
  Ov002_SendDeckTopToGrave(side,1,side!=self->side);
 case 0x7b:
  side=data_ov002_022ce1a8.side;
  if(self->count[side]!=0) return 0x7e;
  data_ov002_022ce1a8.side=1-side;
  return data_ov002_022ce1a8.side!=data_ov002_022cf08c.turnPlayer?0x7e:0x78;
 case 0x78:
  for(i=0;i<2;i++) {
   side=data_ov002_022cf08c.turnPlayer^i;
   func_ov002_021d8750(side,self->count[side+2]);
  }
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
