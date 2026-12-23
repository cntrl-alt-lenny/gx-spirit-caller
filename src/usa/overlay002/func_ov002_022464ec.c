extern int func_0202e1e0(int x);
extern int func_ov002_021ae3c0(int x, int y);
extern void func_ov002_021af8f0(int player, int phase, int card, int arg);
extern int func_ov002_021b03e8(void);
extern void func_ov002_02245018(int arg);
extern int func_ov002_02245cec(int player, int mode);
extern void func_ov002_022460f0(void *buf);
extern void func_ov002_02258080(int arg);
extern void func_ov002_022581cc(int arg);
extern void func_ov002_022582cc(int a, int b, int c);
extern void func_ov002_02258418(int a, int b, int c);
extern void func_ov002_022591d0(int arg);
extern int func_ov002_0228c0c0(void *player, void *arg1);
extern void func_ov002_0229cc78(void *self, unsigned int arg1);
extern void func_ov002_0229cca8(void *self, unsigned int arg1);
struct State {
 char pad0[0x5d4]; int active; char pad1[4]; unsigned char kind;
 char pad2[0xa3]; int step; union { int index; void *ptr; } player; int running; int result;
};
struct Global { char pad0[0xcec]; int player; char pad1[0x54]; int ready; char pad2[8]; int status; char pad3[8]; int card; int value; int choice; char pad4[8]; int side; int index; };
struct Flags { char pad[0x300]; unsigned int unused:5; unsigned int done:1; unsigned int rest:26; };
extern struct State data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern struct Flags data_ov002_022cd888;
extern int data_ov002_022cd664[];
extern char data_ov002_022cabbc[];
int func_ov002_022464ec(void) {
 char buf[0x100];
 int step = data_ov002_022ce1a8.step;
 void *player;
 int mode;
 int kind;
 player = data_ov002_022ce1a8.player.ptr;
 switch (step) {
 case 0:
  if (func_ov002_021b03e8() != 0) { data_ov002_022ce1a8.running = 0; return 1; }
  data_ov002_022ce1a8.result = 0;
  data_ov002_022ce1a8.step++;
 case 1:
 case 5:
  kind = data_ov002_022ce1a8.kind;
  if (((unsigned int)kind == 0x1f || kind == 0x20 || (unsigned int)kind == 0x21) && func_ov002_02245cec((int)player, 0) == 0) {
   data_ov002_022ce1a8.step = 50; return 1;
  }
  if (data_ov002_022cd664[(int)player] == 1) {
   if (func_ov002_02245cec((int)player, 1) != 0 && func_ov002_0228c0c0(player, 0) != 0) data_ov002_022ce1a8.step = 11;
   else data_ov002_022ce1a8.step = 50;
  } else if (data_ov002_022cd664[(int)player] == 2) {
   data_ov002_022ce1a8.step = 20;
  } else {
   if (func_ov002_02245cec((int)player, 0) == 0) {
    func_ov002_0229cc78(buf, 0xcc);
    func_ov002_0229cca8(buf, (unsigned int)data_ov002_022cabbc);
    func_ov002_0229cca8(buf, 0xce);
    mode = 0;
   } else {
    func_ov002_022460f0(buf);
    mode = func_ov002_02245cec((int)player, 1) + 1;
   }
   if (data_ov002_022ce1a8.step == 5) mode = 3;
   func_ov002_021ae3c0((int)buf, mode);
   data_ov002_022ce1a8.step = 2;
  }
  return 1;
 case 2:
  if (data_ov002_022d008c.ready == 0) { data_ov002_022ce1a8.step = 50; return 1; }
  data_ov002_022ce1a8.step = 10;
  data_ov002_022d008c.status = 0;
  return 1;
 case 10:
  func_ov002_022591d0(4);
  data_ov002_022ce1a8.step++;
  return 1;
 case 11:
  if (data_ov002_022d008c.status == 0) { data_ov002_022ce1a8.step = 5; return 1; }
  switch (data_ov002_022d008c.choice) {
  case 3:
   data_ov002_022ce1a8.step = 30;
   return 1;
  case 1:
   func_ov002_021af8f0(data_ov002_022d008c.side, data_ov002_022d008c.index - 11, -1, data_ov002_022d008c.index);
   data_ov002_022ce1a8.step--;
   return 1;
  default:
   data_ov002_022ce1a8.step = step - 1;
   return 1;
  }
 case 20:
  func_ov002_02245018(1);
  data_ov002_022ce1a8.result = 0;
  data_ov002_022cd888.done = 0;
  data_ov002_022ce1a8.step++;
  return 1;
 case 21:
  if (!data_ov002_022cd888.done) return 1;
  if (data_ov002_022ce1a8.result == 0) { data_ov002_022ce1a8.step = 50; return 1; }
  data_ov002_022ce1a8.step = 30;
  return 1;
 case 30:
  switch (data_ov002_022d008c.index) {
  case 11:
   if (func_0202e1e0(data_ov002_022d008c.card) != 0) func_ov002_022581cc(0);
   else func_ov002_022582cc(1, 0, 0);
   break;
  case 12: case 13: case 14: case 15:
   func_ov002_02258418(0, data_ov002_022d008c.side, data_ov002_022d008c.index);
   break;
  default:
   func_ov002_02258080(0);
   break;
  }
  if (data_ov002_022d008c.status != 0) return 1;
  data_ov002_022ce1a8.result = 1;
  data_ov002_022ce1a8.running = 0;
  return 1;
 case 50:
  data_ov002_022ce1a8.player.index = 1 - (int)player;
  if (data_ov002_022ce1a8.player.index != data_ov002_022d008c.player) { data_ov002_022ce1a8.step = 0; return 1; }
  data_ov002_022ce1a8.active = 0;
  data_ov002_022ce1a8.running = 0;
  return 1;
 }
 return 1;
}






