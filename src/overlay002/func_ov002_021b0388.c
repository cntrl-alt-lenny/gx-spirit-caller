#include "game/ov002_duel.h"

extern int func_ov002_021b025c(void *self);
extern int func_ov002_021b02f0(int arg0);
extern int func_ov002_021b4054(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_CountMonsters(int arg0);
int func_ov002_021b0388(void *self) {
 int player = (int)self;
 int other = (1-player)&1;
 int own;
 if (data_ov002_022cf16c.players[other].unk20 != 0) return 2;
 own = player&1;
 if (data_ov002_022cf16c.players[own].unk20 != 0) return 0;
 if (func_ov002_021b025c(self) != 0) return 3;
 if (func_ov002_021b02f0(player) != 0) return 4;
 if (func_ov002_021b4054(data_ov002_022cf16c.turnPlayer,11,0x151e,5) != 0) {
  data_ov002_022cf16c.over = 1;
  if (Ov002_CountMonsters(player) > 0) return 6;
  return 0;
 }
 if (func_ov002_021b4054(player,11,0x169c,1) != 0) return 7;
 if (data_ov002_022cf16c.players[own].unk28 != 0) return 8;
 if (data_ov002_022cf16c.players[other].lifePoints == 0) return 1;
 if (data_ov002_022cf16c.turnCount >= data_ov002_022cf16c.timeUpTurn+4) {
  if (data_ov002_022cf16c.players[own].lifePoints > data_ov002_022cf16c.players[other].lifePoints) return 9;
 }
 return 0;
}
