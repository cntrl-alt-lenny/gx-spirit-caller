#include "../game/ov002_duel.h"

extern int func_ov002_021b4040(int arg0, int arg1, int arg2);
extern int func_ov002_021bd77c(int a, int b);
int func_ov002_021b9dec(int player, int idx) {
 int id;
 id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
 if (idx <= 4) {
  if (id == 0x1a74) {
   id = func_ov002_021b4040(player, idx, id);
   if (id == -1 || func_ov002_021bd77c(id, -1) != 0) return 0x1a74;
  }
  switch (id) {
  case 0x19a6: {
   unsigned f = data_ov002_022cf08c.players[player & 1].slots[idx].flags;
   int a = (f >> 6) & 1;
   int b = ((f >> 1) | (f >> 2)) & 1;
   int h = data_ov002_022cf08c.players[player & 1].slots[idx].active;
   int r = h & ~a;
   if (r & ~b) {
    if (func_ov002_021bd77c(0x18f9, -1) == 0) return 0x18f9;
   }
   break;
  }
  case 0x19bc: {
   unsigned f = data_ov002_022cf08c.players[player & 1].slots[idx].flags;
   int a = (f >> 6) & 1;
   int b = ((f >> 1) | (f >> 2)) & 1;
   int h = data_ov002_022cf08c.players[player & 1].slots[idx].active;
   int r = h & ~a;
   if (r & ~b) {
    if (func_ov002_021bd77c(0x18f6, -1) == 0) return 0x18f6;
   }
   break;
  }
  }
 }
 return id;
}
