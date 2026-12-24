#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id;
 u16 side:1; u16 pad2:15;
 u16 pad3:6; u16 value:9; u16 pad4:1;
} Card;
struct Ctrl { char pad[0x5a8]; int state; int count; };
extern struct Ctrl data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int func_ov002_021ae3dc(int self, int idx);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0227ab74(int a, Ov002CardWord *b, int c, int d, u32 e);
int func_ov002_022182c8(Card *card) {
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  switch(card->id) {
  case 0x1339: Ov002_DealEffectDamage(card,1-card->side,500); break;
  case 0x133a: Ov002_QueueGainLifePoints(card->side,1000); break;
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.count=0;
  if(Ov002_CountFreeMonsterZones(card->side)==0) return 0;
  if(Ov002_CanSpecialSummon(card->side)==0) return 0;
  if(card->id==0x133a || card->id==0x136a) {
   if(Ov002_LacksPlayerEffect1A1B(card->side)==0) return 0;
  }
  if(Ov002_ListCards(card->side,card->id,0)==0) return 0;
 case 0x7e:
  if(Ov002_CountFreeMonsterZones(card->side)==0 || Ov002_ListCards(card->side,card->id,0)==0) return 0x64;
  if(card->id==0x136a && data_ov002_022ce1a8.count!=0) return 0x64;
  if(data_ov002_022cd664[card->side]==1) data_ov002_022cf08c.dialogResult=1;
  else {
   switch(card->id) {
   case 0x1339: func_ov002_021ae3dc(0x35,card->value); break;
   case 0x133a: case 0x136a: func_ov002_021ae3dc(0x34,card->value); break;
   }
  }
  return 0x7d;
 case 0x7d:
  if(data_ov002_022cf08c.dialogResult==0) return 0x64;
  if(data_ov002_022ce1a8.count++==0) func_ov002_021e2a4c();
  switch(card->id) {
  case 0x1339: {
   int side=card->side;
   int index=Ov002_FindInDeckById(side,card->id);
   func_ov002_0227ab74(side,&data_ov002_022cf08c.players[side&1].deck[index],1,0,0);
   break;
  }
  case 0x133a: case 0x136a: {
   int side=card->side;
   int index=Ov002_FindInDeckById(side,card->id);
   func_ov002_0227ab74(side,&data_ov002_022cf08c.players[side&1].deck[index],0,1,0);
   break;
  }
  }
  return 0x7e;
 case 0x64:
  Ov002_QueueDeckShuffle(card->side);
  if(data_ov002_022ce1a8.count!=0) func_ov002_021e2b6c();
  return 0;
 default: return 0;
 }
}
