#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_CanTribute(int a, int b, int c);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
int func_ov002_02270508(int player, int a, int b) {
 int sum = a + b;
 unsigned short link;
 int limit = 0;
 if (sum > 4) return 0;
 if (Ov002_CanTribute(data_ov002_022cd220.player, player, sum) == 0) return 0;
 if (Ov002_GetSlotCardId(player, sum) != 0x10bc) return 0;
 if (Ov002_CountFreeMonsterZones(data_ov002_022cd220.player) == 0) {
  if (data_ov002_022cd220.player != player) return 0;
  if (Ov002_IsZoneUsable(player, sum) == 0) return 0;
 }
 switch (data_ov002_022cd220.card) {
 case 0xfde: limit = 2; break;
 case 0xfdf: limit = 4; break;
 case 0xfe9: limit = 6; break;
 }
 link = data_ov002_022cf08c.players[player & 1].slots[sum].chain;
 while (link != 0) {
  Ov002Node *node = &data_ov002_022cf08c.nodes[link];
  int type = node->kind;
  link = node->next;
  if (type == 10) {
   int pair = node->pair;
   int p = (unsigned char)pair;
   int idx = (unsigned char)(pair >> 8);
   if (data_ov002_022cf08c.players[p & 1].slots[idx].card.id == 0xfee && ((data_ov002_022cf08c.players[p & 1].slots[idx].flags >> 6) & 1) == 0) {
    if (Ov002_GetSlotCounterBelowLimit(p, idx) >= limit) return 0x800;
   }
  }
 }
 return 0;
}
