#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x494]; int index; unsigned short entries[128]; };

extern struct State data_ov002_022ce1a8;
extern unsigned short data_ov002_022ce640[];
extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForDramaticRescue(int player, int unused, int idx) {
 int id = data_ov002_022cf08c.players[player & 1].hand[idx].id;
 int i, count, start; unsigned value;
 if (Card_IsMonster(id) == 0) return;
 if (func_ov002_021ca360(player, id) == 0) return;
 start = data_ov002_022ce1a8.index;
 count = data_ov002_022ce640[start & 127];
 i = 0;
 if (count > 0) {
  value = data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player;
  do {
   i++;
   { unsigned short entry = data_ov002_022ce1a8.entries[(start + i) & 127];
   if (entry == value) return; }
  } while (i < count);
 }
 Ov002_AddToCardList(player, HAND, idx);
}
