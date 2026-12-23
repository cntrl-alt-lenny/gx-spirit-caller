typedef unsigned short u16;
struct Self { u16 id; u16 pad[3]; u16 slots[2]; };
struct Context { char pad[0x5a8]; int state; int index; };
struct Player { char pad[0xcec]; int player; };
struct Selection { char pad[0xb2]; u16 id; };
struct Record;
extern struct Context data_ov002_022ce1a8;
extern struct Player data_ov002_022d008c;
extern struct Selection data_ov002_022d0d8c;
extern int func_ov002_021b9a84(int unused0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
/* The unused input is the preceding call's result in the original. */
extern void func_ov002_021e2b6c();
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0226b0a4(int arg0, int arg1, int arg2);
extern void func_ov002_0227ab74(int a, struct Record *b, int c, int d, unsigned int e);
int func_ov002_0222f6c4(struct Self *self) {
 int side = data_ov002_022d008c.player ^ data_ov002_022ce1a8.index;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  data_ov002_022ce1a8.index = 0;
  self->slots[0] = 0;
  self->slots[1] = 0;
  return 0x7f;
 case 0x7f:
  if (func_ov002_021ca1d8(side) == 0) return 0x78;
  if (func_ov002_021bc538(side) == 0) return 0x78;
  if (func_ov002_022535a4(side, self->id, 0) == 0) return 0x79;
  func_ov002_0226b0a4(side, self->id, 0);
  return 0x7e;
 case 0x7e:
  self->slots[side] = data_ov002_022d0d8c.id;
  return 0x78;
 case 0x79:
  func_ov002_0226af64(1-side);
  return 0x78;
 case 0x78:
  if (++data_ov002_022ce1a8.index < 2) return 0x7f;
  data_ov002_022ce1a8.index = 0;
  func_ov002_021e2a4c(0);
  return 0x77;
 case 0x77:
  if (self->slots[side] != 0) {
   int record = func_ov002_021b9a84(self->slots[side]);
   func_ov002_0227ab74(side, (struct Record *)record, 1, 0, (unsigned int)self->id << 16);
  }
  if (++data_ov002_022ce1a8.index < 2) return 0x77;
  return 0x6e;
 case 0x6e:
  func_ov002_021e277c(data_ov002_022d008c.player);
  func_ov002_021e277c(1-data_ov002_022d008c.player);
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
