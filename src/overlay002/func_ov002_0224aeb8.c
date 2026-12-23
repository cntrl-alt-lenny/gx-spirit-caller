#include "game/ov002_duel.h"

struct State { char pad[0x494]; int index; u16 entries[128]; };
extern struct State data_ov002_022ce288;

extern int func_ov002_021c84e0(int player, int slot);
extern unsigned int func_0202b8a8(int id);
extern unsigned int func_0202b878(int id);
extern int func_ov002_021c33e4(int a, int b, int c);
extern int func_ov002_0224ae3c(int n, int target);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224aeb8(int player) {
 int flags[13];
 int n, i, k;
 unsigned j;
 n = 0;
 for (i = 1; i <= 12; i++) flags[i] = 0;
 for (i = 0; i <= 4; i++) {
  if (data_ov002_022cf16c.players[player & 1].slots[i].card.id != 0) {
   data_ov002_022ce288.entries[(data_ov002_022ce288.index + n) & 0x7f] = func_ov002_021c84e0(player, i);
   n++;
  }
 }
 j = 0;
 if (data_ov002_022cf16c.players[player & 1].graveCount <= j) return;
 do {
  int id = data_ov002_022cf16c.players[player & 1].grave[j].id;
  k = func_0202b8a8(id);
  if (func_0202b878(id) == 3 && func_ov002_021c33e4(player, player, j) != 0) {
   if (flags[k] || func_ov002_0224ae3c(n - 1, k)) {
    flags[k] = 1;
    func_ov002_02253458(player, 14, j);
   }
  }
  j++;
 } while (j < data_ov002_022cf16c.players[player & 1].graveCount);
}
