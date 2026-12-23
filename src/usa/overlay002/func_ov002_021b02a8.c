struct Player { int value; char pad[2148]; };
struct State { char pad[224]; int flag; char pad2[3080]; int side; unsigned int turn; unsigned int start; };
extern struct Player data_ov002_022cf0ac[];
extern struct Player data_ov002_022cf0b4[];
extern struct Player data_ov002_022cf08c[];
extern struct State data_ov002_022d008c;
extern int func_ov002_021b017c(void *self);
extern int func_ov002_021b0210(int arg0);
extern int func_ov002_021b3f74(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021bbe70(int arg0);
int func_ov002_021b02a8(void *self) {
 int player = (int)self;
 int other = (1-player)&1;
 int own;
 if (data_ov002_022cf0ac[other].value != 0) return 2;
 own = player&1;
 if (data_ov002_022cf0ac[own].value != 0) return 0;
 if (func_ov002_021b017c(self) != 0) return 3;
 if (func_ov002_021b0210(player) != 0) return 4;
 if (func_ov002_021b3f74(data_ov002_022d008c.side,11,0x151e,5) != 0) {
  data_ov002_022d008c.flag = 1;
  if (func_ov002_021bbe70(player) > 0) return 6;
  return 0;
 }
 if (func_ov002_021b3f74(player,11,0x169c,1) != 0) return 7;
 if (data_ov002_022cf0b4[own].value != 0) return 8;
 if (data_ov002_022cf08c[other].value == 0) return 1;
 if (data_ov002_022d008c.turn >= data_ov002_022d008c.start+4) {
  if (data_ov002_022cf08c[own].value > data_ov002_022cf08c[other].value) return 9;
 }
 return 0;
}
