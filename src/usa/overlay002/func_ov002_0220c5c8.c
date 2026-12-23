typedef unsigned short u16;
struct Card {
 u16 id;
 u16 player:1;
 u16 row:5;
 u16 type:6;
 u16 pad:2;
 u16 other:1;
 u16 last:1;
};
extern int func_ov002_021b3538(int player, int idx);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021bc7e8(int a, int b, int c);
extern int func_ov002_021bc5ac(int self);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_0223f5dc(struct Card *self);
extern int func_ov002_02253600(void *self, int arg1, int arg2);
extern char data_ov002_022cf09c[];
int func_ov002_0220c5c8(struct Card *self) {
 int slot;
 int side = self->player ^ self->other;
 int row;
 slot = func_ov002_021b3538(self->player, self->row);
 if (slot == 0xffff) return 0;
 if (!func_ov002_021b3dec(self->player, self->row, self->id)) return 0;
 row = (unsigned char)(slot >> 8);
 slot = (unsigned char)slot;
 if (!func_ov002_021bc7e8(side, slot, row)) return 0;
 if (!func_ov002_021bc5ac(side)) {
  if (slot != side || !func_ov002_021bc1a8(slot, row)) return 0;
 }
 if (!func_ov002_021ca1d8(side)) return 0;
 if (*(int *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == 0) {
  int value = func_ov002_0223f5dc(self);
  if (!func_ov002_02253600((void *)self->player, self->id, value)) return 0;
 }
 return 1;
}
