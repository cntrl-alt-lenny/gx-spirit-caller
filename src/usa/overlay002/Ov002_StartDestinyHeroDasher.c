#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct { char pad[0x5b4]; int state; } State;
extern State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
int Ov002_StartDestinyHeroDasher(Ov002Effect *p, Ov002Effect *arg1) {
 unsigned int i;
 int last, count;
 switch(gOv002_Chain.state) {
 case 0:
  if(Ov002_CanActivateSummonFromHandList(p,arg1)==0) return -1;
  if(gOv002_PlayerTypes[p->player]==1) gOv002_Duel.dialogResult=Ov002_AiAnswerEffectPrompt(p);
  else Ov002_AskYesNoAboutCard(250,p->copy);
  gOv002_Chain.state++;
  return 0;
 case 1:
  if(gOv002_Duel.dialogResult==0) return -1;
  Ov002_QueueCardActivation(p->player,p->slot,p->copy);
  count=0;
  i=0;
  if(i<gOv002_Duel.players[p->player & 1].handCount) {
   do {
    if(Ov002_CountListableCards(p->player,p->id,i)!=0) { last=i; count++; }
    i++;
   } while(i<gOv002_Duel.players[p->player & 1].handCount);
  }
  if(count==0) return -1;
  if(count==1) {
   p->targets[0]=gOv002_Duel.players[p->player & 1].hand[last].player + gOv002_Duel.players[p->player & 1].hand[last].index*2;
   gOv002_Chain.state=4;
   return 0;
  }
  gOv002_Chain.state++;
  return 0;
 case 2:
  Ov002_ShowPrompt(p->player,MSG_SUMMON_FROM_HAND);
  if(gOv002_PlayerTypes[p->player]==1) Ov002_AiPickTarget(p->player,p->id,Ov002_GetOwnListableHandAction);
  else Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
  gOv002_Chain.state++;
  return 0;
 case 3:
  if(Ov002_IsTargetPicked()!=0) {
   p->targets[0]=gOv002_Duel.players[gOv002_Duel.selectedPlayer & 1].hand[gOv002_Duel.selectedIndex].player + gOv002_Duel.players[gOv002_Duel.selectedPlayer & 1].hand[gOv002_Duel.selectedIndex].index*2;
   gOv002_Chain.state++;
   return 0;
  }
  gOv002_Chain.state--;
  return 0;
 case 4:
  Ov002_QueueShowHandCard(p->player,p->targets[0]);
  Ov002_AddPlayerEffect(p->player,p->id,5,p->copy);
  return 1;
 }
 return 0;
}
