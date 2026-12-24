#include "../game/ov002_duel.h"

struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { u16 id; u16 side:1; u16 row:5; u16 rest:10; u16 pad4:6; u16 number:9; u16 rest4:1; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };

extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern void func_ov002_021c4bbc(int side, int row, int *out);
extern void func_ov002_021d8fd0(int flag, int arg1, int arg2);
int func_ov002_02214d68(struct Node *self) {
 int pair;
 int info[11];
 Ov002Slot *entry = &data_ov002_022cf08c.players[self->side & 1].slots[self->row];
 if (self->number != entry->card.index * 2 + entry->card.player) return 0;
 if (data_ov002_022cf08c.players[self->side & 1].slots[self->row].active == 0) return 0;
 if (func_ov002_0223de48(self, 0, &pair)) {
  int side = (u8)pair;
  int row = (u8)((u16)pair >> 8);
  if (data_ov002_022cf08c.players[side & 1].slots[row].card.id && data_ov002_022cf08c.players[side & 1].slots[row].active) {
   int a, b;
   func_ov002_021c4bbc(side, row, info);
   a = info[8];
   if (a > 0xffff) a = 0xffff;
   b = info[7];
   if (b > 0xffff) b = 0xffff;
   func_ov002_021d8fd0(self->side, self->row, (u16)b | ((u16)a << 16));
  }
 }
 return 0;
}
