#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc7e8(int self, int player, int slot);
int func_ov002_02270cf8(int player, int a, int b) {
 int sum = a + b;
 int i, j;
 if (sum > 4) return 0;
 if (func_ov002_021bc7e8(data_ov002_022cd220.player, player, sum) == 0) return 0;
 if (func_ov002_021b9dec(player, sum) != data_ov002_022cd220.count + 0x1119) return 0;
 if (player != data_ov002_022cd220.player) {
  if (data_ov002_022cf08c.players[player & 1].slots[sum].active == 0) return 0;
 }
 if (func_ov002_021bc538(data_ov002_022cd220.player) == 0) {
  if (player == data_ov002_022cd220.player) {
   if (func_ov002_021bc1a8(player, sum) != 0) return 0x800;
  }
  for (i=0; i<data_ov002_022cd220.count; i++) {
   int pair = data_ov002_022cd220.list[i];
   if ((pair & 0xff) == data_ov002_022cd220.player) {
    if (func_ov002_021bc1a8(pair & 0xff, (pair >> 8) & 0xff) != 0) return 0x800;
   }
  }
  for (i=data_ov002_022cd220.count+1; i<3; i++) {
   for (j=0; j<=4; j++) {
    if (func_ov002_021b9dec(data_ov002_022cd220.player,j) == i+0x1119) {
     if (func_ov002_021bc7e8(data_ov002_022cd220.player,data_ov002_022cd220.player,j) != 0) {
      if (func_ov002_021bc1a8(data_ov002_022cd220.player,j) != 0) return 0x800;
     }
    }
   }
  }
  return 0;
 }
 return 0x800;
}
