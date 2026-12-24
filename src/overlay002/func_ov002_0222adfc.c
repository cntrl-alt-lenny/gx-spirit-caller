#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 card; };
extern char data_ov002_022ce288[];

extern int func_ov002_02257594(void *arg0, int arg1);
extern int func_ov002_021e27c0(int self_thing, int arg1);
extern void func_ov002_021e2b1c(int arg0);
extern int func_ov002_021c3ae4(int arg0, int arg1);
extern int func_0202df78(int id, int arg);
extern void func_ov002_0226afd0(int arg0, int arg1, int arg2);
extern void func_ov002_021d7b44(int a, Ov002CardWord *b, int c);
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_0226af78(int arg0, int arg1);
int func_ov002_0222adfc(struct Self *self, int arg1) {
 u32 i;
 int card = self->card;
 switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
 case 0x80: {
  int n;
  if (func_ov002_02257594(self, arg1) == 0) return 0;
  func_ov002_021e27c0(1-self->player, 1);
  func_ov002_021e2b1c(0x1e);
  n = func_ov002_021c3ae4(1-self->player, (u16)card);
  if (n == 0) return 0x78;
  if (n == 1) {
   i = 0;
   if (i < data_ov002_022cf16c.players[(1-self->player)&1].handCount) {
    do {
     if (func_0202df78(data_ov002_022cf16c.players[(1-self->player)&1].hand[i].id, card) != 0)
      data_ov002_022cf16c.replyValues[0] = i;
     i++;
    } while (i < data_ov002_022cf16c.players[(1-self->player)&1].handCount);
   }
   return 0x7e;
  }
  return 0x7f;
 }
 case 0x7f:
  func_ov002_0226afd0(1-self->player, self->id, card);
  return 0x7e;
 case 0x7e:
  func_ov002_021d7b44(1-self->player, &data_ov002_022cf16c.players[(1-self->player)&1].hand[data_ov002_022cf16c.replyValues[0]], 1);
  return 0x64;
 case 0x78:
  func_ov002_021ae400(self->player, 0x11);
  return 0x77;
 case 0x77:
  func_ov002_0226af78(self->player, 1);
  return 0x64;
 case 0x64:
  func_ov002_021e27c0(1-self->player, 0);
  return 0;
 }
 return 0;
}
