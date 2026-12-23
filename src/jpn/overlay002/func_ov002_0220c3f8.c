struct Self {
 unsigned short f0;
 unsigned short bit:1;
 unsigned short row:5;
 unsigned short kind:6;
 unsigned short pad:4;
};
struct State { int f0; unsigned int player; int busy; int pad[5]; unsigned int row; };
extern struct State data_ov002_022cd314;
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c8[];
extern unsigned int func_ov002_021c921c(unsigned int a, unsigned int b);
int func_ov002_0220c3f8(struct Self *self) {
 if (self->kind == 20) {
  unsigned int mask, flags;
  int bit, row;
  if (data_ov002_022cd314.busy != 0) return 0;
  if (*(unsigned short *)(data_ov002_022cf0c4 + (data_ov002_022cd314.player & 1) * 0x868 + data_ov002_022cd314.row * 20) == 0) return 0;
  mask = func_ov002_021c921c(data_ov002_022cd314.player, data_ov002_022cd314.row);
  bit = self->bit;
  row = self->row;
  flags = *(unsigned int *)(data_ov002_022cf0c8 + (bit & 1) * 0x868 + row * 20);
  if (flags & mask) return 1;
  return 0;
 }
 return 1;
}



