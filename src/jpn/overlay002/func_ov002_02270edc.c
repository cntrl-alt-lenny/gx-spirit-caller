#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022c84e8[];

extern int func_ov002_021b9750(int target);
extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc7e8(int self, int player, int slot);
int func_ov002_02270edc(int player, int a, int b) {
 int id = data_ov002_022c84e8[data_ov002_022cd220.count];
 int flag = 0;
 int i, j;
 int sum;
 if (func_ov002_021bc538(data_ov002_022cd220.player) == 0) {
  flag = 1;
  for (i = 0; i < data_ov002_022cd220.count; i++) {
   int pair = func_ov002_021b9750(data_ov002_022cd220.refs[i]);
   if (pair >= 0 && (unsigned char)pair == data_ov002_022cd220.player) {
    if (func_ov002_021bc1a8((unsigned char)pair, (unsigned char)((unsigned short)pair >> 8)) != 0) flag = 0;
   }
  }
  for (i = data_ov002_022cd220.count + 1; i < 3; i++) {
   int next = data_ov002_022c84e8[i];
   for (j = 0; j <= 4; j++) {
    if (next == func_ov002_021b9dec(data_ov002_022cd220.player, j) && func_ov002_021bc7e8(data_ov002_022cd220.player, data_ov002_022cd220.player, j) != 0) {
     if (func_ov002_021bc1a8(data_ov002_022cd220.player, j) != 0) { flag = 0; break; }
    }
   }
  }
 }
 sum = a + b;
 if (sum <= 4) {
  if (func_ov002_021bc7e8(data_ov002_022cd220.player, player, sum) == 0) return 0;
  if (player != data_ov002_022cd220.player) {
   if (data_ov002_022cf08c.players[player & 1].slots[sum].active == 0) return 0;
  }
  if (id != func_ov002_021b9dec(player, sum)) return 0;
  if (flag != 0) {
   if (player != data_ov002_022cd220.player || func_ov002_021bc1a8(player, sum) == 0) return 0;
  }
  return 0x800;
 }
 if (flag == 0 && player == data_ov002_022cd220.player && a == 11) {
  if (id != data_ov002_022cf08c.players[player & 1].hand[b].id) return 0;
  return 0x800;
 }
 return 0;
}
