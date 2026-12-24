#include "../game/ov002_duel.h"

struct Ov002Self { u16 id; u16 player:1; u16 idx:5; u16 pad:6; u16 mode:2; u16 rest:2; u16 pad4:6; u16 value:9; u16 top:1; };
struct Node;
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a,int b);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021afac0(void);
extern int func_ov002_021b4174(int a,int b);
extern int Ov002_FindInDeckById(int player,int arg1);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_GetSlotAttack(int a,int b);
extern int func_ov002_021d5918(struct Ov002Self *arg0,int arg1,int arg2,u16 arg3,u16 arg4,u16 arg5);
extern void Ov002_QueueAddSlotEffectForCopy(int arg0,int arg1,int arg2,unsigned short arg3);
extern int func_ov002_021d7c1c(struct Ov002Self *,int,int *);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern int Ov002_ReturnSlotToDeck(int a,int b,int c);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern int Ov002_CountListableCards(int self,int arg1,int arg2);
extern int func_ov002_02257564(int arg0,int arg1,int arg2);
extern void func_ov002_0226af64(int arg0);
int func_ov002_0221e5d0(struct Ov002Self *self) {
 int n, packed, player, idx, total;
 if (self->mode == 2) {
  switch(data_ov002_022ce1a8.state) {
  case 0x80:
   n=Ov002_FindInDeckById(self->player,self->id);
   if(n>=0) {
    if(Ov002_AddDeckCardToHand(self->player,&data_ov002_022cf08c.players[self->player&1].deck[n])) return 0x64;
   }
   func_ov002_021ae320(self->player,0x15);
   return 0x6f;
  case 0x6f:
   func_ov002_0226af64(1-self->player);
   return 0x64;
  case 0x64:
   Ov002_QueueDeckShuffle(self->player);
   return 0;
  }
 } else if(func_ov002_021b4174(self->value,self->id)<3) {
  switch(data_ov002_022ce1a8.state) {
  case 0x80:
   if(Ov002_CountListableCards(self->player,self->id,0)==0) return 0;
   func_ov002_021ae320(self->player,0x5e);
   return 0x7f;
  case 0x7f:
   Ov002_OpenCardList(self->player,6,self->id,0);
   return 0x7e;
  case 0x7e:
   if(func_ov002_021afac0()==0xe) func_ov002_021d7c1c(self,self->player,Ov002_GetChosenListCard());
   else Ov002_AddDeckCardToHand(self->player,Ov002_GetChosenListCard());
   return 0x7d;
  case 0x7d:
   {
    int v=self->value;
    int i=self->idx;
    int p=self->player;
    Ov002CardWord *row = &data_ov002_022cf08c.players[p&1].slots[i].card;
    if(v!=row->index*2+row->player) return 0;
    Ov002_ReturnSlotToDeck((int)self,p,i);
    Ov002_QueueDeckShuffle(self->value&1);
    Ov002_QueueAddSlotEffectForCopy(self->value,self->id,5,0);
    return 0;
   }
  }
 } else if(Ov002_IsTargetStillThere((struct Node *)self,0,&packed)) {
  player=(u8)packed;
  idx=(u8)((u16)packed>>8);
  if(func_ov002_02257564((int)self,player,idx)) {
   total=Ov002_GetSlotAttack(player,idx);
   total=total*Ov002_CountMonsters(1-self->player)/10;
   if(total>0xffff) total=0xffff;
   func_ov002_021d5918(self,player,idx,self->id,2,(u16)total);
  }
 }
 return 0;
}
