#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CanIncreaseSlotCounter(int arg0, int arg1);
extern void func_ov002_021d9054(int arg0, int arg1, int arg2);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_0226675c(int player) {
 if (data_ov002_022cf08c.scanIndex <= 5) {
  int p = player & 1;
  int n;
  do {
   n = data_ov002_022cf08c.scanIndex + 5;
   if (Ov002_GetSlotCardId(player, n) == 0x1a7e) {
    if (data_ov002_022cf08c.players[p].slots[n].active && Ov002_CanIncreaseSlotCounter(player, n)) {
    unsigned w;
    unsigned h;
    func_ov002_021d9054(player, n, 1);
    w = data_ov002_022cf08c.players[p].slots[n].flags;
    h = data_ov002_022cf08c.players[p].slots[n].active;
    if ((h & ~((w >> 6) & 1)) & ~(((w >> 1) | (w >> 2)) & 1)) {
     func_ov002_021e2fc4((((unsigned)player << 31) & 0x80000000) | 0x4200000 | (((unsigned)n << 16) & 0x1f0000) | 0x1a7e, (u16)(data_ov002_022cf08c.players[p].slots[n].card.index * 2 + data_ov002_022cf08c.players[p].slots[n].card.player), 0);
    }
    data_ov002_022cf08c.scanIndex++;
    return 0;
    }
   }
   data_ov002_022cf08c.scanIndex++;
  } while (data_ov002_022cf08c.scanIndex <= 5);
 }
 return 1;
}
