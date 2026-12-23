#include "../game/ov002_duel.h"

struct State { u16 f0, f2, f4; char pad[0x806]; int active, state; };
extern struct State data_ov002_022ce870;

extern int func_ov002_021b9cf4(int arg0, int arg1);
extern void func_ov002_021b204c(int idx, int val, int flag);
extern void func_ov002_021b1e40(int a0, int a1, int a2, int a3, int a4);
extern int func_ov002_0229acd0(int cmd, int a, int b, int c);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021d3d70(void) {
 int slot;
 int side = (data_ov002_022ce870.f0 & 0x8000) ? 1 : 0;
 slot = data_ov002_022ce870.f2;
 int value = func_ov002_021b9cf4(side, slot);
 int count = (value == 0 || value > data_ov002_022ce870.f4) ? data_ov002_022ce870.f4 : value;
 if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id == 0) {
  data_ov002_022ce870.active = 0;
  return;
 }
 switch (data_ov002_022ce870.state) {
 case 0:
  func_ov002_021b204c(data_ov002_022cf08c.players[side & 1].slots[slot].chain, 0x1130, 1);
  func_ov002_021b1e40(side, slot, 3, 0x1130, count);
  func_ov002_0229acd0(0x26, side, slot, count);
  data_ov002_022ce870.state++;
  break;
 case 1:
  if (func_ov002_0229c6e8(0x26) == 0)
   data_ov002_022ce870.active = 0;
  break;
 }
}
