typedef unsigned short u16;
struct Ov002Self { u16 f0, f2; u16 pad:2; u16 disabled:1; u16 rest:13; };
struct node;
struct Node;
struct State { char pad[0x5a8]; int action; };
struct Row { unsigned id:13; unsigned rest:19; char pad[16]; };
struct Table { char pad[0x30]; struct Row rows[1]; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c4[];
extern u16 func_ov002_0223dda4(struct node *, int);
extern int func_ov002_0223de48(struct Node *, int, int *);
extern int func_ov002_021d630c(struct Ov002Self *, int, int, int);
extern void func_ov002_021e2ca4(int, int, int, int);
extern int func_ov002_021df618(int, int);
extern int func_ov002_021e2a2c(int);
extern void func_ov002_02253dbc(int, int);
extern int func_ov002_021c83c8(int, int);
extern int func_ov002_021de3e8(struct Ov002Self *, int, int);
/* The original passes no argument; the definition only has an unused parameter. */
extern void func_ov002_021e2a4c();
/* The original passes no argument; the definition only has an unused parameter. */
extern void func_ov002_021e2b6c();
int func_ov002_02213884(struct Ov002Self *self) {
 int packed, player, row, sideoff, rowoff, id;
 if (self->disabled) return 0;
 packed = func_ov002_0223dda4((struct node *)self, 0);
 player = packed & 0xff;
 row = (int)(u16)packed >> 8;
 row = row & 0xff;
 sideoff = (player & 1) * 0x868;
 rowoff = (short)row * 20;
 id = ((struct Table *)(data_ov002_022cf08c + sideoff))->rows[(short)row].id;
 switch (data_ov002_022ce1a8.action) {
 case 0x80:
  if (func_ov002_0223de48((struct Node *)self, 0, 0) &&
      *(u16 *)(data_ov002_022cf0c2 + sideoff + rowoff) != 0 &&
      *(u16 *)(data_ov002_022cf0c4 + sideoff + rowoff) == 0) {
   func_ov002_021e2a4c();
   func_ov002_021d630c(self, player, row, 1);
   func_ov002_021e2ca4(player, row, 2, 1);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  func_ov002_021df618(player, id);
  func_ov002_021e2a2c(30);
  func_ov002_02253dbc(-1, 0);
  return 0x7e;
 case 0x7e:
  if (func_ov002_021c83c8(player, row) > 2000) {
   func_ov002_021d630c(self, player, row, 0);
   func_ov002_021e2ca4(player, row, 2, 0);
  } else {
   func_ov002_021de3e8(self, player, row);
  }
  func_ov002_021e2b6c();
  return 1;
 }
 return 0;
}


