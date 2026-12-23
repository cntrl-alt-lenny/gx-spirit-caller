typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 id; u16 side:1; u16 rest:15; u16 pad4; u16 count:8; u16 rest6:8; u16 arr8[5]; u16 f18; };
extern u16 func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_022575c8(struct node *a0, int a1, int a2);
struct Slot { u16 id; u16 pad2[2]; u16 f6; u16 f8; u16 pada[5]; };
struct Player { char pad0[0x30]; struct Slot slots[11]; char pad10c[0x75c]; };
extern struct Player data_ov002_022cf16c[];
int func_ov002_0228b0a0(struct node *self, struct node *other) {
 int pair, side, slot;
 int result;
 if (other == 0) return 0;
 if (other->side == self->side) return 0;
 if (other->count == 1) {
  pair = func_ov002_0223de94(other, 0);
  if ((u8)((u16)pair >> 8) <= 10) {
   pair = func_ov002_0223de94(other, 0);
   side = (u8)pair;
   slot = (u8)((u16)pair >> 8);
   if (func_ov002_022575c8(self, side, slot)) {
    u16 save1 = data_ov002_022cf16c[side & 1].slots[slot].f8;
    u16 save2 = data_ov002_022cf16c[side & 1].slots[slot].f6;
    data_ov002_022cf16c[side & 1].slots[slot].f8 = 0;
    data_ov002_022cf16c[side & 1].slots[slot].f6 = 1;
    result = func_ov002_022575c8(other, side, slot);
    data_ov002_022cf16c[side & 1].slots[slot].f8 = save1;
    data_ov002_022cf16c[side & 1].slots[slot].f6 = save2;
    if (!result) return 1;
   }
  }
 }
 return 0;
}
