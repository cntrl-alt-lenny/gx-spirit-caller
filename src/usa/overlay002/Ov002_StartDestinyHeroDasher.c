#include "../game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1, index:5, rest:10;
 unsigned short pad4:6, slot:9, rest4:1;
 unsigned short f6, result;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int func_ov002_021ff37c(Self *p, int unused1);
extern int func_ov002_0227dd08(Self *p);
extern int func_ov002_021ae3dc(int self, int idx);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_AiPickTarget(int a, int b, int (*callback)(int,int,int));
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int func_ov002_022106c4(int a, int b, int c);
int Ov002_StartDestinyHeroDasher(Self *p, int arg1) {
 unsigned int i;
 int last, count;
 switch(data_ov002_022ce1a8.state) {
 case 0:
  if(func_ov002_021ff37c(p,arg1)==0) return -1;
  if(data_ov002_022cd664[p->side]==1) data_ov002_022cf08c.dialogResult=func_ov002_0227dd08(p);
  else func_ov002_021ae3dc(250,p->slot);
  data_ov002_022ce1a8.state++;
  return 0;
 case 1:
  if(data_ov002_022cf08c.dialogResult==0) return -1;
  Ov002_QueueCardActivation(p->side,p->index,p->slot);
  count=0;
  i=0;
  if(i<data_ov002_022cf08c.players[p->side & 1].handCount) {
   do {
    if(Ov002_CountListableCards(p->side,p->id,i)!=0) { last=i; count++; }
    i++;
   } while(i<data_ov002_022cf08c.players[p->side & 1].handCount);
  }
  if(count==0) return -1;
  if(count==1) {
   p->result=data_ov002_022cf08c.players[p->side & 1].hand[last].player + data_ov002_022cf08c.players[p->side & 1].hand[last].index*2;
   data_ov002_022ce1a8.state=4;
   return 0;
  }
  data_ov002_022ce1a8.state++;
  return 0;
 case 2:
  func_ov002_021ae320(p->side,0x11e);
  if(data_ov002_022cd664[p->side]==1) Ov002_AiPickTarget(p->side,p->id,func_ov002_022106c4);
  else func_ov002_02259204((int)func_ov002_022106c4);
  data_ov002_022ce1a8.state++;
  return 0;
 case 3:
  if(Ov002_IsTargetPicked()!=0) {
   p->result=data_ov002_022cf08c.players[data_ov002_022cf08c.selectedPlayer & 1].hand[data_ov002_022cf08c.selectedIndex].player + data_ov002_022cf08c.players[data_ov002_022cf08c.selectedPlayer & 1].hand[data_ov002_022cf08c.selectedIndex].index*2;
   data_ov002_022ce1a8.state++;
   return 0;
  }
  data_ov002_022ce1a8.state--;
  return 0;
 case 4:
  Ov002_QueueShowHandCard(p->side,p->result);
  Ov002_AddPlayerEffect(p->side,p->id,5,p->slot);
  return 1;
 }
 return 0;
}
