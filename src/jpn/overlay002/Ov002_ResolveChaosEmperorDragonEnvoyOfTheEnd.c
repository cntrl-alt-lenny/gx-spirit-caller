#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
 u16 unused4:5; u16 active:1; u16 unused5:10;
 u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15;
} Card;
struct State { char pad[0x5a8]; int phase; int count; };
extern struct State data_ov002_022ce1a8;

extern int func_ov002_021c22cc(int player, int index);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotsToGrave(int a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
int Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd(Card *self) {
 int player, i;
 switch (data_ov002_022ce1a8.phase) {
 case 0x80:
  data_ov002_022ce1a8.count=0;
  for(player=0; player<2; player++) {
   for(i=0; i<=10; i++) {
    if(func_ov002_021c22cc(player,i)) data_ov002_022ce1a8.count++;
   }
  }
  Ov002_SendSlotsToGrave((int)self,-1);
  return 0x7f;
 case 0x7f:
  player=self->side;
  if(data_ov002_022cf08c.players[player & 1].handCount==0) return 0x7e;
  Ov002_SendHandCardToGrave(player,data_ov002_022cf08c.players[player & 1].hand,0);
  data_ov002_022ce1a8.count++;
  return 0x7f;
 case 0x7e:
  player=1-self->side;
  if(data_ov002_022cf08c.players[player & 1].handCount==0) return 0x7d;
  Ov002_SendHandCardToGrave(player,data_ov002_022cf08c.players[player & 1].hand,0);
  data_ov002_022ce1a8.count++;
  return 0x7e;
 case 0x7d:
  Ov002_DealEffectDamage(self,1-self->side,data_ov002_022ce1a8.count*0x12c);
  return 0;
 }
 return 0;
}
