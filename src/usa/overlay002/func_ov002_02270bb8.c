#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int func_ov002_021c22cc(int a, int b);
int func_ov002_02270bb8(int player, int a, int b) {
 int sum = a + b;
 if (player != data_ov002_022cd220.player) return 0;
 if (sum > 4) return 0;
 if (data_ov002_022cf08c.players[player & 1].slots[sum].card.id == 0) return 0;
 if (Ov002_CountFreeMonsterZones(data_ov002_022cd220.player) == 0) {
  if (player != data_ov002_022cd220.player || Ov002_IsZoneUsable(player, sum) == 0) return 0;
 }
 switch (data_ov002_022cd220.card) {
 case 0x1895:
  if (Ov002_SlotMatchesCardId(player, sum, 0x1522)) return 0x800;
  break;
 case 0x19a6:
  if (func_ov002_021c22cc(player, sum) == 0) return 0;
  if (Ov002_SlotMatchesCardId(player, sum, 0x18f9)) return 0x800;
  break;
 }
 return 0;
}
