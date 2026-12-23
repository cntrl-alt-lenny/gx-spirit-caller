typedef unsigned short u16;
struct State { u16 f0, f2, f4; char pad[0x806]; int active, state; };
struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { struct Card card; char pad[16]; };
struct Player { char pad[0x30]; struct Entry cards[5]; char tail[2004]; };
struct HalfEntry { u16 value; char pad[18]; };
extern struct State data_ov002_022ce870;
extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf0c6[][0x868];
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
 if (data_ov002_022cf08c[side & 1].cards[slot].card.id == 0) {
  data_ov002_022ce870.active = 0;
  return;
 }
 switch (data_ov002_022ce870.state) {
 case 0:
  func_ov002_021b204c(((struct HalfEntry *)data_ov002_022cf0c6[side & 1])[slot].value, 0x1130, 1);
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
