#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 card; };
extern char data_ov002_022ce1a8[];

extern int func_ov002_022574ac(void *arg0, int arg1);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueWait(int arg0);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Card_HasSameName(int id, int arg);
extern void func_ov002_0226aee0(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int a, Ov002CardWord *b, int c);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_0226ae88(int arg0, int arg1);
int Ov002_ResolveDDDesignator(struct Self *self, int arg1) {
 u32 i;
 int card = self->card;
 switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
 case 0x80: {
  int n;
  if (func_ov002_022574ac(self, arg1) == 0) return 0;
  Ov002_QueueSetHandOpen(1-self->player, 1);
  Ov002_QueueWait(0x1e);
  n = Ov002_CountInHand(1-self->player, (u16)card);
  if (n == 0) return 0x78;
  if (n == 1) {
   i = 0;
   if (i < data_ov002_022cf08c.players[(1-self->player)&1].handCount) {
    do {
     if (Card_HasSameName(data_ov002_022cf08c.players[(1-self->player)&1].hand[i].id, card) != 0)
      data_ov002_022cf08c.replyValues[0] = i;
     i++;
    } while (i < data_ov002_022cf08c.players[(1-self->player)&1].handCount);
   }
   return 0x7e;
  }
  return 0x7f;
 }
 case 0x7f:
  func_ov002_0226aee0(1-self->player, self->id, card);
  return 0x7e;
 case 0x7e:
  Ov002_QueueRemoveFromPlayByHandCopy(1-self->player, &data_ov002_022cf08c.players[(1-self->player)&1].hand[data_ov002_022cf08c.replyValues[0]], 1);
  return 0x64;
 case 0x78:
  func_ov002_021ae320(self->player, 0x11);
  return 0x77;
 case 0x77:
  func_ov002_0226ae88(self->player, 1);
  return 0x64;
 case 0x64:
  Ov002_QueueSetHandOpen(1-self->player, 0);
  return 0;
 }
 return 0;
}
