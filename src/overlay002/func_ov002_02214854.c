typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
struct Self { u16 id; u16 side:1; u16 row:5; u16 pad:6; u16 mode:2; u16 pad2:2; u16 pad3:6; u16 key:9; u16 pad4:1; };
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
struct State { char pad[0x5a8]; int state, index, value; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern struct State data_ov002_022ce288;
extern int func_ov002_021b9aa8(u32 a, u32 b);
extern int func_ov002_021bc618(int arg0);
extern int func_ov002_021bc6c4(int arg0);
extern int func_ov002_021ca2b8(int a);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021deac8(int a, int side, int idx);
extern int func_ov002_021df818(Card *card, int side, int amount);
/* This caller passes a player number in r0; the thunk forwards it unchanged. */
extern void func_ov002_021e2550(void *self, int a, int b, int c);
extern void func_ov002_021e276c(int player, int a, int b, int c);
extern int func_ov002_021e286c(int arg0);
extern void func_ov002_0227ac64(int a, struct Record *b, int c, int d, u32 e);
int func_ov002_02214854(struct Self *self) {
 if (self->mode != 2) {
  int side = self->side;
  int row = self->row;
  int off = (side & 1) * 0x868;
  int rowoff = row * 0x14;
  struct Record *entry = (struct Record *)(data_ov002_022cf16c + off + 0x30 + rowoff);
  if (self->key != entry->value * 2 + entry->bit) return 0;
  if (*(u16 *)(data_ov002_022cf1a4 + off + rowoff) == 0) return 0;
  func_ov002_021e276c(1 - side, self->id, 5, self->key);
  func_ov002_021deac8((int)self, self->side, self->row);
  func_ov002_021e286c(1 - self->side);
 } else {
  int index;
  int value;
  struct Record *record;
  switch (data_ov002_022ce288.state) {
  case 0x80:
   index = func_ov002_021b9aa8(self->side, self->key);
   if (index >= 0) {
    if (func_ov002_021bc618(self->side) == 0 || func_ov002_021ca2b8(self->side) == 0) {
     func_ov002_021e2550(self->side, index, (int)(data_ov002_022cf16c + (self->side & 1) * 0x868 + 0x120 + index * 4), 0);
     return 0;
    }
    data_ov002_022ce288.index = index;
    return 0x7f;
   }
   return 0;
  case 0x7f:
   value = func_ov002_021bc6c4(self->side);
   index = data_ov002_022ce288.index;
   record = (struct Record *)(data_ov002_022cf16c + (self->side & 1) * 0x868 + 0x120 + index * 4);
   data_ov002_022ce288.value = value;
   func_ov002_0227ac64(self->side, record, 1, 1, 1);
   return 0x7e;
  case 0x7e:
   func_ov002_021d59cc(self->side, data_ov002_022ce288.value, self->id, 5, self->side);
   func_ov002_021df818((Card *)self, self->side, 1000);
   return 0;
  }
 }
 return 0;
}
