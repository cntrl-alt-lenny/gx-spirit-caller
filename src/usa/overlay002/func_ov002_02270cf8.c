#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
int func_ov002_02270cf8(int player, int a, int b) {
 int sum = a + b;
 int i, j;
 if (sum > 4) return 0;
 if (Ov002_CanTribute(data_ov002_022cd220.player, player, sum) == 0) return 0;
 if (Ov002_GetSlotCardId(player, sum) != data_ov002_022cd220.count + 0x1119) return 0;
 if (player != data_ov002_022cd220.player) {
  if (data_ov002_022cf08c.players[player & 1].slots[sum].active == 0) return 0;
 }
 if (Ov002_CountFreeMonsterZones(data_ov002_022cd220.player) == 0) {
  if (player == data_ov002_022cd220.player) {
   if (Ov002_IsZoneUsable(player, sum) != 0) return 0x800;
  }
  for (i=0; i<data_ov002_022cd220.count; i++) {
   int pair = data_ov002_022cd220.list[i];
   if ((pair & 0xff) == data_ov002_022cd220.player) {
    if (Ov002_IsZoneUsable(pair & 0xff, (pair >> 8) & 0xff) != 0) return 0x800;
   }
  }
  for (i=data_ov002_022cd220.count+1; i<3; i++) {
   for (j=0; j<=4; j++) {
    if (Ov002_GetSlotCardId(data_ov002_022cd220.player,j) == i+0x1119) {
     if (Ov002_CanTribute(data_ov002_022cd220.player,data_ov002_022cd220.player,j) != 0) {
      if (Ov002_IsZoneUsable(data_ov002_022cd220.player,j) != 0) return 0x800;
     }
    }
   }
  }
  return 0;
 }
 return 0x800;
}
