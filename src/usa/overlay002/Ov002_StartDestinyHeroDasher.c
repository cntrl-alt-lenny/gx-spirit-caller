#include "game/ov002_choice_ids.h"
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

extern int Ov002_CanActivateSummonFromHandList(Self *effect, int context);
extern int Ov002_AiAnswerEffectPrompt(Self *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
int Ov002_StartDestinyHeroDasher(Self *p, int arg1) {
 unsigned int i;
 int last, count;
 switch(data_ov002_022ce1a8.state) {
 case 0:
  if(Ov002_CanActivateSummonFromHandList(p,arg1)==0) return -1;
  if(data_ov002_022cd664[p->side]==1) data_ov002_022cf08c.dialogResult=Ov002_AiAnswerEffectPrompt(p);
  else Ov002_AskYesNoAboutCard(250,p->slot);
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
  Ov002_ShowPrompt(p->side,MSG_SUMMON_FROM_HAND);
  if(data_ov002_022cd664[p->side]==1) Ov002_AiPickTarget(p->side,p->id,Ov002_GetOwnListableHandAction);
  else func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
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
