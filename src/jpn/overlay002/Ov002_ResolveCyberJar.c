#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:6; u16 kind:6; u16 :4; u16 :2; u16 blocked:1; u16 :13; u16 pad; u16 masks[4]; };
struct State { char pad[0x5a8]; int mode, player, timer; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cdba8;
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int func_ov002_021c97ac(int player,int area,int index);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca360(int arg0,int arg1);
extern int Ov002_QueueMoveCopyDeckToHand(int arg0,Ov002CardWord *rec,int arg2);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void func_ov002_021d8750(unsigned player,unsigned mask);
extern int Ov002_DestroySlots(int a,int b);
extern int Ov002_QueueDestroyCardInBattleBuffer(struct Self *card,int idx);
extern void Ov002_QueueSendCardId(int player,int cardId);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueHandShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveCyberJar(struct Self *self) {
 Ov002Player *row;
 int mode, zero;
 int player, side, id, i;

 if (self->blocked) return 0;

 mode=data_ov002_022ce1a8.mode;
 switch(mode) {
 case 0x80:
  Ov002_DestroySlots((int)self,0x1f001f);
  if(self->kind == 0x15) { Ov002_QueueDestroyCardInBattleBuffer(self,0); Ov002_QueueDestroyCardInBattleBuffer(self,1); }
  return 0x7f;
 case 0x7f:

  data_ov002_022ce1a8.player=data_ov002_022cf08c.turnPlayer;
  data_ov002_022ce1a8.timer=5;
  self->masks[0]=self->masks[1]=0;
  self->masks[2]=Ov002_CanSpecialSummon(0);
  self->masks[3]=Ov002_CanSpecialSummon(1);
  Ov002_QueueWait(30); func_ov002_021e2a4c();
  return 0x7e;
 case 0x7e:
  player=data_ov002_022ce1a8.player;
  if(data_ov002_022cf08c.players[player&1].deckCount) {
   row=&data_ov002_022cf08c.players[player&1];
   side=row->deck[0].player; id=row->deck[0].id;
   Ov002_QueueSendCardId(player,id);
   if(!func_ov002_021c97ac(player,DECK,0)) Ov002_QueueFlipDeckTopDisplay(player);
   Ov002_QueueShowTargetAtDeckTop(player);
   if(Card_IsMonster(id) && (int)Card_GetLevel(id)<5 && func_ov002_021ca360(player,id)) {
    if(Ov002_CountFreeMonsterZones(side)>0 && self->masks[side+2]!=0) {
     Ov002_CopyCardWord(&data_ov002_022cdba8,(const int *)row->deck); return 0x7d;
    }
    Ov002_SendDeckTopToGrave(player,1,0); return 0x7a;
   }
   return 0x7c;
  }
  return 0x7a;
 case 0x7d:
  side=((Ov002CardWord *)&data_ov002_022cdba8)->player;
  func_ov002_0227acc8(side,&data_ov002_022cdba8,0,0);
  self->masks[side] |= 1<<Ov002_FindFreeMonsterZone(side);
  return 0x7a;
 case 0x7c:
  player=data_ov002_022ce1a8.player;
  Ov002_QueueMoveCopyDeckToHand(player,data_ov002_022cf08c.players[player&1].deck,0);
  return 0x7a;
 case 0x7a:
  if(--data_ov002_022ce1a8.timer>0) return 0x7e;
  data_ov002_022ce1a8.player=1-data_ov002_022ce1a8.player;
  data_ov002_022ce1a8.timer=5;
  return data_ov002_022ce1a8.player!=data_ov002_022cf08c.turnPlayer ? 0x7e:0x78;
 case 0x78:
  for(i=0;i<2;i++) { player=data_ov002_022cf08c.turnPlayer^i; func_ov002_021d8750(player,self->masks[player]); }
  for(i=0;i<2;i++) Ov002_QueueHandShuffle(data_ov002_022cf08c.turnPlayer^i);
  func_ov002_021e2b6c(); return 0;
 default: return 0;
 }
}
