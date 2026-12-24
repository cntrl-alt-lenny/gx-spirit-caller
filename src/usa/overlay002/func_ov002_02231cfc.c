#include "../game/ov002_duel.h"

struct node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 u16 pad6:6; u16 val:9; u16 rest4:1;
};

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern unsigned short Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(void *self, int i, int *out);
extern int func_ov002_02257564(void *self, int a, int b);
extern void func_ov002_0226b02c(int a, int b);
int func_ov002_02231cfc(struct node *self) {
 int owner = self->owner & 1;
 int slot = self->slot;
 Ov002CardWord *e = &data_ov002_022cf08c.players[owner].slots[slot].card;
 int r;
 int a, b;
 if (self->val != e->index * 2 + e->player) return 0;
 if (data_ov002_022cf08c.players[owner].slots[slot].active == 0) return 0;
 if (Ov002_IsTargetStillThere(self, 0, 0)) {
  r = Ov002_GetTargetSlot(self, 0);
  a = (u8)r;
  b = (u8)((u16)r >> 8);
  if (func_ov002_02257564(self, a, b)) {
   owner = self->owner;
   Ov002_QueueAddSlotEffect(a, b, (u8)owner | ((u8)self->slot << 8), 6, self->owner);
   func_ov002_0226b02c(a, b);
  }
 }
 return 0;
}
