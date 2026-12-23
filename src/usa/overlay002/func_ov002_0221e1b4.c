typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 masks[2]; u16 count; };
struct State { char pad[0x5a8]; int mode; int remaining; };
struct Totals { char pad[0x14]; int a; char pad2[0x864]; int b; };
struct Result { char pad[0xd70]; int player, lo, hi; };
extern struct State data_ov002_022ce1a8;
extern struct Totals data_ov002_022cf08c;
extern struct Result data_ov002_022d008c;
extern int func_ov002_0225761c(void *self);
extern int func_ov002_021de318(int a, int b);
extern void func_ov002_021e267c(int self, int a, int b, int c);
extern int func_ov002_022576f4(void *self);
extern void func_ov002_0229ce00(char *dst, const char *fmt, int val);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_021d864c(int arg0, int arg1);
int func_ov002_0221e1b4(struct Self *self) {
 char buf[256];
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  data_ov002_022ce1a8.remaining = data_ov002_022cf08c.a + data_ov002_022cf08c.b;
  func_ov002_021de318((int)self, func_ov002_0225761c(self));
  func_ov002_021e267c(self->player, self->id, 1, 0);
  return 0x7f;
 case 0x7f:
  { int a = data_ov002_022cf08c.a; int b = data_ov002_022cf08c.b; data_ov002_022ce1a8.remaining = (a + b) - data_ov002_022ce1a8.remaining; }
  self->masks[0] = self->masks[1] = 0;
  self->count = 1;
  if (data_ov002_022ce1a8.remaining <= 0) return 0;
  if (func_ov002_022576f4(self) == 0) return 0;
  func_ov002_0229ce00(buf, (const char *)0x119, data_ov002_022ce1a8.remaining);
  func_ov002_021ae320(self->player, (int)buf);
  return 0x7e;
 case 0x7e:
  if (func_ov002_02257790(self, func_ov002_021e7494) == 0) return 0x7c;
  func_ov002_02259274(self->player, self->id, (int)func_ov002_021e7494);
  return 0x7d;
 case 0x7d:
  if (func_ov002_0225930c()) {
   int player = data_ov002_022d008c.player;
   int shift = data_ov002_022d008c.lo + data_ov002_022d008c.hi;
   self->masks[player] |= 1 << shift;
   func_ov002_021d864c(player, shift);
   if (--data_ov002_022ce1a8.remaining) return 0x7e;
   return 0x7c;
  }
  return 0x7e;
 case 0x7c:
  func_ov002_021de318((int)self, self->masks[0] | (self->masks[1] << 16));
  return 0;
 }
 return 0;
}






