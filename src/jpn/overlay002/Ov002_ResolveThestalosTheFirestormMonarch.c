#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
 u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15;
} Card;
struct State { char pad[0x5a8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
int Ov002_ResolveThestalosTheFirestormMonarch(Card *card) {
 switch(data_ov002_022ce1a8.phase) {
 case 0x80: {
  int side=1-card->side;
  if(data_ov002_022cf08c.players[side&1].handCount==0) return 0;
  Ov002_RequestRandomDiscard(side,1,1);
  return 0x7f;
 }
 case 0x7f:
  if(Ov002_GoesToGrave(data_ov002_022cf08c.replyValues[0])!=0) {
   int id=data_ov002_022cf08c.records[data_ov002_022cf08c.replyValues[0]].id;
   if(Card_IsMonster(id)!=0) {
    Ov002_DealEffectDamage(card,1-card->side,Card_GetLevel(id)*100);
   }
  }
  return 0;
 default: return 0;
 }
}
