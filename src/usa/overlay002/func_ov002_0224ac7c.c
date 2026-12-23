#include "../game/ov002_duel.h"

struct State { char pad[0x494]; int index; unsigned short entries[128]; };

extern struct State data_ov002_022ce1a8;
extern unsigned short data_ov002_022ce640[];
extern int func_0202e1e0(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224ac7c(int player, int unused, int idx) {
 int id = data_ov002_022cf08c.players[player & 1].hand[idx].id;
 int i, count, start; unsigned value;
 if (func_0202e1e0(id) == 0) return;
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
 func_ov002_02253370(player, 11, idx);
}
