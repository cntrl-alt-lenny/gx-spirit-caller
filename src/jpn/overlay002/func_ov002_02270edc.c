#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022c84e8[];

extern int Ov002_FindSlotByCopy(int target);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
int func_ov002_02270edc(int player, int a, int b) {
 int id = data_ov002_022c84e8[data_ov002_022cd220.count];
 int flag = 0;
 int i, j;
 int sum;
 if (Ov002_CountFreeMonsterZones(data_ov002_022cd220.player) == 0) {
  flag = 1;
  for (i = 0; i < data_ov002_022cd220.count; i++) {
   int pair = Ov002_FindSlotByCopy(data_ov002_022cd220.refs[i]);
   if (pair >= 0 && (unsigned char)pair == data_ov002_022cd220.player) {
    if (Ov002_IsZoneUsable((unsigned char)pair, (unsigned char)((unsigned short)pair >> 8)) != 0) flag = 0;
   }
  }
  for (i = data_ov002_022cd220.count + 1; i < 3; i++) {
   int next = data_ov002_022c84e8[i];
   for (j = 0; j <= 4; j++) {
    if (next == Ov002_GetSlotCardId(data_ov002_022cd220.player, j) && Ov002_CanTribute(data_ov002_022cd220.player, data_ov002_022cd220.player, j) != 0) {
     if (Ov002_IsZoneUsable(data_ov002_022cd220.player, j) != 0) { flag = 0; break; }
    }
   }
  }
 }
 sum = a + b;
 if (sum <= 4) {
  if (Ov002_CanTribute(data_ov002_022cd220.player, player, sum) == 0) return 0;
  if (player != data_ov002_022cd220.player) {
   if (data_ov002_022cf08c.players[player & 1].slots[sum].active == 0) return 0;
  }
  if (id != Ov002_GetSlotCardId(player, sum)) return 0;
  if (flag != 0) {
   if (player != data_ov002_022cd220.player || Ov002_IsZoneUsable(player, sum) == 0) return 0;
  }
  return 0x800;
 }
 if (flag == 0 && player == data_ov002_022cd220.player && a == 11) {
  if (id != data_ov002_022cf08c.players[player & 1].hand[b].id) return 0;
  return 0x800;
 }
 return 0;
}
