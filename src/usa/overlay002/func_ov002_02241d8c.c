typedef unsigned short u16;
struct node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 u16 pad4;
 u16 pad6;
 u16 pad8;
 u16 fa;
};
struct Self { u16 code; struct { u16 side:1; u16 rest:15; } flags; };
struct S0223f684 { u16 f0; u16 bit0:1; u16 b1_13:13; u16 bit14:1; u16 b15:1; };
struct G { char pad[0x5b8]; int state; };
extern struct G data_ov002_022ce1a8;
struct Battle { int player; int other; };
extern struct Battle data_ov002_022cd314;
extern int data_ov002_022cd664[];
extern struct { char pad[0xd44]; int v; } data_ov002_022d008c;
extern int func_ov002_021ae3a4(int x);
extern int func_ov002_02202c6c(struct node *self, struct node *other);
extern int func_ov002_022576f4(void *self);
extern int func_ov002_02240ea0(struct Self *self, u16 *arg);
extern int func_ov002_0223f59c(struct S0223f684 *self, int arg1);
int func_ov002_02241d8c(struct node *self, struct node *other) {
 int a, b;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  a = func_ov002_02202c6c(self, other) == 2;
  b = self->category == 0x12 && data_ov002_022cd314.player != self->owner && data_ov002_022cd314.other == self->owner && func_ov002_022576f4(self) != 0;
  if (a && b) {
   data_ov002_022ce1a8.state = 10;
   return 0;
  }
  if (a) self->fa = 1; else self->fa = 2;
  break;
 case 10:
  if (data_ov002_022cd664[self->owner] == 1) data_ov002_022d008c.v = 2;
  else func_ov002_021ae3a4(0x109);
  data_ov002_022ce1a8.state++;
  return 0;
 case 11:
  self->fa = data_ov002_022d008c.v + 1;
  data_ov002_022ce1a8.state = 0;
  break;
 }
 switch (self->fa) {
 case 1: return func_ov002_02240ea0((struct Self *)self, (u16 *)other);
 case 2: return func_ov002_0223f59c((struct S0223f684 *)self, (int)other);
 }
 return 1;
}
