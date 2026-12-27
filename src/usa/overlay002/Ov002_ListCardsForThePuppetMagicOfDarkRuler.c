#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x494]; int index; u16 entries[128]; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_GetSlotLevel(int player, int slot);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanMakeCardListLevelSum(int n, int target);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForThePuppetMagicOfDarkRuler(int player, int unused1, int unused2) {
 int flags[13];
 int n, i, k;
 unsigned j;
 n = 0;
 for (i = 1; i <= 12; i++) flags[i] = 0;
 for (i = 0; i <= 4; i++) {
  if (data_ov002_022cf08c.players[player & 1].slots[i].card.id != 0) {
   data_ov002_022ce1a8.entries[(data_ov002_022ce1a8.index + n) & 0x7f] = Ov002_GetSlotLevel(player, i);
   n++;
  }
 }
 j = 0;
 if (data_ov002_022cf08c.players[player & 1].graveCount <= j) return;
 do {
  int id = data_ov002_022cf08c.players[player & 1].grave[j].id;
  k = Card_GetLevel(id);
  if (Card_GetType(id) == 3 && func_ov002_021c3304(player, player, j) != 0) {
   if (flags[k] || Ov002_CanMakeCardListLevelSum(n - 1, k)) {
    flags[k] = 1;
    Ov002_AddToCardList(player, GRAVE, j);
   }
  }
  j++;
 } while (j < data_ov002_022cf08c.players[player & 1].graveCount);
}
