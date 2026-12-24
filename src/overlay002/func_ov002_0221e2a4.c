#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 masks[2]; u16 count; };
struct State { char pad[0x5a8]; int mode; int remaining; };
extern struct State data_ov002_022ce288;

extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_DestroySlots(int a, int b);
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern int Ov002_CountFittingSlots(void *self);
extern void func_ov002_0229cf10(char *dst, const char *fmt, int val);
extern void func_ov002_021ae400(int a, int b);
extern int func_ov002_021e7584(void *arg0, int arg1, int arg2);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d873c(int arg0, int arg1);
int func_ov002_0221e2a4(struct Self *self) {
 char buf[256];
 switch (data_ov002_022ce288.mode) {
 case 0x80:
  data_ov002_022ce288.remaining = data_ov002_022cf16c.players[0].graveCount + data_ov002_022cf16c.players[1].graveCount;
  Ov002_DestroySlots((int)self, Ov002_GetFittingSlots(self));
  Ov002_AddPlayerEffect(self->player, self->id, 1, 0);
  return 0x7f;
 case 0x7f:
  { int a = data_ov002_022cf16c.players[0].graveCount; int b = data_ov002_022cf16c.players[1].graveCount; data_ov002_022ce288.remaining = (a + b) - data_ov002_022ce288.remaining; }
  self->masks[0] = self->masks[1] = 0;
  self->count = 1;
  if (data_ov002_022ce288.remaining <= 0) return 0;
  if (Ov002_CountFittingSlots(self) == 0) return 0;
  func_ov002_0229cf10(buf, (const char *)0x119, data_ov002_022ce288.remaining);
  func_ov002_021ae400(self->player, (int)buf);
  return 0x7e;
 case 0x7e:
  if (Ov002_CountSlotsWhere(self, func_ov002_021e7584) == 0) return 0x7c;
  Ov002_StartSlotSelection(self->player, self->id, (int)func_ov002_021e7584);
  return 0x7d;
 case 0x7d:
  if (Ov002_IsTargetPicked()) {
   int player = data_ov002_022cf16c.selectedPlayer;
   int shift = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
   self->masks[player] |= 1 << shift;
   func_ov002_021d873c(player, shift);
   if (--data_ov002_022ce288.remaining) return 0x7e;
   return 0x7c;
  }
  return 0x7e;
 case 0x7c:
  Ov002_DestroySlots((int)self, self->masks[0] | (self->masks[1] << 16));
  return 0;
 }
 return 0;
}
