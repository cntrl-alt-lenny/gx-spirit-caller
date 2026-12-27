#include "../game/ov002_duel.h"

struct Node;
struct node;
struct Self { u16 id; u16 side:1; u16 idx:5; u16 rest:10; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_TryDestroyFirstTarget(void *self);
int Ov002_ResolveDestroyOnDieTwoThroughFive(struct Self *self) {
 int ret;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
   ret = Ov002_GetTargetSlot((struct node *)self, 0);
   if (Ov002_EffectStillFitsSlot((int)self, (u8)ret, (u8)((u16)ret >> 8))) return 0x7f;
  }
  return 0;
 case 0x7f:
  Ov002_RequestDieRoll(self->side, self->idx);
  return 0x7e;
 case 0x7e:
  if (data_ov002_022cf08c.replyValues[0] != 1 && data_ov002_022cf08c.replyValues[0] != 6) Ov002_TryDestroyFirstTarget(self);
  return 0;
 }
 return 0;
}
