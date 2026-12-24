#include "../game/ov002_duel.h"

extern int func_ov002_021b017c(void *self);
extern int func_ov002_021b0210(int arg0);
extern int func_ov002_021b3f74(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_CountMonsters(int arg0);
int func_ov002_021b02a8(void *self) {
 int player = (int)self;
 int other = (1-player)&1;
 int own;
 if (data_ov002_022cf08c.players[other].unk20 != 0) return 2;
 own = player&1;
 if (data_ov002_022cf08c.players[own].unk20 != 0) return 0;
 if (func_ov002_021b017c(self) != 0) return 3;
 if (func_ov002_021b0210(player) != 0) return 4;
 if (func_ov002_021b3f74(data_ov002_022cf08c.turnPlayer,11,0x151e,5) != 0) {
  data_ov002_022cf08c.over = 1;
  if (Ov002_CountMonsters(player) > 0) return 6;
  return 0;
 }
 if (func_ov002_021b3f74(player,11,0x169c,1) != 0) return 7;
 if (data_ov002_022cf08c.players[own].unk28 != 0) return 8;
 if (data_ov002_022cf08c.players[other].lifePoints == 0) return 1;
 if (data_ov002_022cf08c.turnCount >= data_ov002_022cf08c.timeUpTurn+4) {
  if (data_ov002_022cf08c.players[own].lifePoints > data_ov002_022cf08c.players[other].lifePoints) return 9;
 }
 return 0;
}
