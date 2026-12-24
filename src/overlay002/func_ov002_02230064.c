#include "game/ov002_duel.h"

struct Node { u16 id; u16 owner:1; u16 slot:5; u16 rest:10; u16 low:6; u16 value:9; u16 high:1; };
extern char data_ov002_022ce288[];

extern int func_ov002_021c92ec(int a, int b, int unused, int d);
extern void func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d90c0(int a, int b, int c);
extern void func_ov002_0226b0f0(int a, int b, int c, int d);
int func_ov002_02230064(struct Node *self) {
 switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
 case 0x80:
  if (self->value != data_ov002_022cf16c.players[self->owner & 1].slots[self->slot].card.index * 2 + data_ov002_022cf16c.players[self->owner & 1].slots[self->slot].card.player) return 0;
  if (data_ov002_022cf16c.players[self->owner & 1].slots[self->slot].active == 0) return 0;
  func_ov002_0226b0f0(self->owner, self->id, 1, (1 << func_ov002_021c92ec(self->owner,self->slot,data_ov002_022cf16c.players[self->owner & 1].slots[self->slot].active,self->slot * 20)) ^ 0xff);
  return 0x7f;
 case 0x7f:
  func_ov002_021d90c0(self->owner,self->slot,data_ov002_022cf16c.replyValues[1]);
  func_ov002_021d59cc(self->owner,self->slot,self->id,3,(u16)data_ov002_022cf16c.serial);
  return 0;
 }
 return 0;
}
