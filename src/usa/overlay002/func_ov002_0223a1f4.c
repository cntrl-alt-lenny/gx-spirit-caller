#include "../game/ov002_duel.h"

struct Node;
struct node;
struct Self { u16 id; u16 side:1; u16 idx:5; u16 rest:10; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0226b168(int player, int slot);
extern int func_ov002_0220e428(void *self);
int func_ov002_0223a1f4(struct Self *self) {
 int ret;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
   ret = Ov002_GetTargetSlot((struct node *)self, 0);
   if (func_ov002_02257564((int)self, (u8)ret, (u8)((u16)ret >> 8))) return 0x7f;
  }
  return 0;
 case 0x7f:
  func_ov002_0226b168(self->side, self->idx);
  return 0x7e;
 case 0x7e:
  if (data_ov002_022cf08c.replyValues[0] != 1 && data_ov002_022cf08c.replyValues[0] != 6) func_ov002_0220e428(self);
  return 0;
 }
 return 0;
}
