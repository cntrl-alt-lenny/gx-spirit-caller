typedef unsigned short u16;
struct Obj { u16 _0; u16 side:1; u16 slot:5; u16 type:6; u16 _q:4; char _4[16]; int f14; };
struct Ov002Self;
typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce288;
extern int data_ov002_022cd744[];
extern struct { char pad[0xd44]; int result; } data_ov002_022d016c;
extern struct { char pad[0xb2]; u16 flag; } data_ov002_022d0e6c;
extern struct { int f0; int f4; char pad[0x14]; int f1c; int f20; } data_ov002_022cd3f4;
/* The original forwards incoming r1 to this call. The matched callee only reads obj. */
extern int func_ov002_0220b258(struct Obj *obj, int arg1);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern int func_ov002_021ae664(int x);
extern void func_ov002_0226b22c(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021d6808(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern int func_ov002_021c8470(int a, int b);
extern int func_ov002_021c84a8(int a, int b);
extern int func_ov002_021df818(Card *card, int side, int amount);
int func_ov002_02233778(struct Obj *self, int arg1) {
 int amount;
 switch (data_ov002_022ce288.state) {
 case 0x80:
  if (!func_ov002_0220b258(self, arg1)) return 0;
  if (data_ov002_022cd744[self->side] == 1) {
   data_ov002_022d016c.result = func_ov002_021b00d0(2);
  } else {
   func_ov002_021ae664(0x38);
  }
  return 0x7f;
 case 0x7f:
  func_ov002_0226b22c(self->side, self->slot, 1, data_ov002_022d016c.result);
  return 0x7e;
 case 0x7e:
  if (data_ov002_022d0e6c.flag) {
   func_ov002_021d6808((struct Ov002Self *)self, data_ov002_022cd3f4.f4, data_ov002_022cd3f4.f20, 0, 0);
  } else {
   amount = func_ov002_021c8470(data_ov002_022cd3f4.f0, data_ov002_022cd3f4.f1c);
   amount -= func_ov002_021c84a8(data_ov002_022cd3f4.f4, data_ov002_022cd3f4.f20);
   if (amount <= 0) amount = 0;
   func_ov002_021df818((Card *)self, self->side, amount);
  }
  return 0;
 default: return 0;
 }
}
