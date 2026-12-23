typedef unsigned short u16;
typedef unsigned char u8;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { u16 id; u16 side:1; u16 rest:15; u16 pad4; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct node;
struct Record { unsigned card:13; unsigned bit:1; unsigned pad:8; unsigned value:8; unsigned pad2:2; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern int data_ov002_022cd664[];
extern char data_ov002_022d008c[];
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021de8e4(int a, int b, int c);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int player, int phase, int card, int arg);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021ae558(int p, unsigned int b, unsigned int c);
extern void func_ov002_0227ab74(int a, struct Record *b, int c, int d, unsigned e);
int func_ov002_0223a50c(struct Node *self) {
 int x, y;
 int ret;
 struct Record *r;
 int flags;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (func_ov002_0223de48(self, 0, 0)) {
   ret = func_ov002_0223dda4((struct node *)self, 0);
   x = (u8)ret;
   y = (u8)((u16)ret >> 8);
   if (func_ov002_02257564((int)self, x, y)) {
    *(u16 *)((char *)self + 0xa) = func_ov002_021b9dec(x, y);
    *(u16 *)((char *)self + 0xc) = ((struct Record *)(data_ov002_022cf08c + (x & 1) * 0x868 + y * 20 + 0x30))->bit;
    if (func_ov002_021de8e4((int)self, x, y)) {
     func_ov002_021e277c(*(u16 *)((char *)self + 0xc));
     return 0x7f;
    }
   }
  }
  return 0;
 case 0x7f:
  if (!func_ov002_021bc538(*(u16 *)((char *)self + 0xc))) return 0;
  if (!func_ov002_021ca1d8(self->side)) return 0;
  if (!func_ov002_022535a4(self->side, self->id, *(u16 *)((char *)self + 0xa) | (*(u16 *)((char *)self + 0xc) << 16))) return 0;
  func_ov002_021ae320(self->side, 0xf0);
  return 0x7e;
 case 0x7e:
  func_ov002_021af8f0(self->side, 6, self->id, *(u16 *)((char *)self + 0xa) | (*(u16 *)((char *)self + 0xc) << 16));
  return 0x7d;
 case 0x7d:
  if (data_ov002_022cd664[self->side] == 1) {
   *(int *)(data_ov002_022d008c + 0xd44) = 0;
  } else {
   r = (struct Record *)func_ov002_021afa94();
   func_ov002_021ae558(0xf7, ((struct Record *)func_ov002_021afa94())->value * 2 + r->bit, 1);
  }
  return 0x7c;
 case 0x7c:
  flags = 0;
  if (*(u16 *)((char *)self + 0xc) != self->side) flags = 0x10;
  func_ov002_0227ab74(*(u16 *)((char *)self + 0xc), (struct Record *)func_ov002_021afa94(), 1, *(int *)(data_ov002_022d008c + 0xd44), (u16)flags | (self->id << 16));
  break;
 }
 return 0;
}

