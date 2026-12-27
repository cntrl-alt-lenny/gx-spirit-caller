struct Self {
 unsigned short f0;
 unsigned short bit:1;
 unsigned short row:5;
 unsigned short kind:6;
 unsigned short pad:4;
};
struct State { int f0; unsigned int player; int busy; int pad[5]; unsigned int row; };
extern struct State gOv002_Battle;
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1a8[];
extern unsigned int Ov002_GetSlotAttributeMask(unsigned int a, unsigned int b);
int Ov002_CanActivateBattleByAttributeMask(struct Self *self) {
 if (self->kind == 20) {
  unsigned int mask, flags;
  int bit, row;
  if (gOv002_Battle.busy != 0) return 0;
  if (*(unsigned short *)(data_ov002_022cf1a4 + (gOv002_Battle.player & 1) * 0x868 + gOv002_Battle.row * 20) == 0) return 0;
  mask = Ov002_GetSlotAttributeMask(gOv002_Battle.player, gOv002_Battle.row);
  bit = self->bit;
  row = self->row;
  flags = *(unsigned int *)(data_ov002_022cf1a8 + (bit & 1) * 0x868 + row * 20);
  if (flags & mask) return 1;
  return 0;
 }
 return 1;
}



