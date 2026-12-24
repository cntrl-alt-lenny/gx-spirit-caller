#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
extern struct { char pad[0x5a8]; int state, count, other; } data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
extern int Ov002_DrawCards(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int func_ov002_022106c4(int a, int b, int c);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int player, int id, int (*callback)(int,int,int));
int Ov002_ResolveMagicalMallet(struct Self *self) {
 int player = self->side;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  data_ov002_022ce1a8.count = 0;
  data_ov002_022ce1a8.other = 0;
  player = self->side;
  if (!data_ov002_022cf08c.players[player & 1].handCount) return 0;
  func_ov002_021ae320(player,0x1f);
  return 0x7f;
 case 0x7f:
  if (!data_ov002_022cf08c.players[player & 1].handCount) return 0x7d;
  if (data_ov002_022cd664[player] == 1)
   Ov002_AiPickTarget(player,self->id,func_ov002_022106c4);
  else func_ov002_02259204((int)func_ov002_022106c4);
  return 0x7e;
 case 0x7e:
  if (Ov002_IsTargetPicked()) {
   int index = data_ov002_022cf08c.selectedIndex;
   if (player != data_ov002_022cf08c.players[self->side & 1].hand[index].player)
    data_ov002_022ce1a8.other = 1;
   data_ov002_022ce1a8.count++;
   Ov002_QueueMoveCopyHandToDeck(self->side,index,1);
   return 0x7f;
  }
  return data_ov002_022ce1a8.count ? 0x7d : 0x80;
 case 0x7d:
  Ov002_QueueDeckShuffle(player);
  if (data_ov002_022ce1a8.other) Ov002_QueueDeckShuffle(1-player);
  return 0x7c;
 case 0x7c:
  Ov002_DrawCards(player,data_ov002_022ce1a8.count);
  return 0;
 }
 return 0;
}
