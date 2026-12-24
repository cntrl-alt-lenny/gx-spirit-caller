#include "../game/ov002_duel.h"

extern char data_ov002_022ce1a8[];
extern int Card_IsArchfiend(int x);
extern int Ov002_DestroySlotByCardId(int a, int b, int c, int d);
int func_ov002_022564dc(void) {
 int side;
 int p;
 int i;
 int j;
 int cnt;
 for (p = 0; p < 2; p++) {
  side = data_ov002_022cf08c.turnPlayer ^ p;
  for (i = 5; i < 10; i++) {
   unsigned f;
   if (data_ov002_022cf08c.players[side & 1].slots[i].card.id != 0x169a) continue;
   if (data_ov002_022cf08c.players[side & 1].slots[i].active == 0) continue;
   f = data_ov002_022cf08c.players[side & 1].slots[i].flags;
   if ((f >> 6) & 1) continue;
   if (((f >> 1) | (f >> 2)) & 1) {
    if (*(int *)(data_ov002_022ce1a8 + 0x484) == 0) continue;
   }
   cnt = 0;
   for (j = 0; j <= 10; j++) {
    if (data_ov002_022cf08c.players[side & 1].slots[j].active != 0) {
     unsigned g = data_ov002_022cf08c.players[side & 1].slots[j].flags;
     if (!(((g >> 1) | (g >> 2)) & 1)) {
      if (Card_IsArchfiend(data_ov002_022cf08c.players[side & 1].slots[j].card.id) != 0) cnt++;
     }
    }
   }
   if (cnt == 0) {
    Ov002_DestroySlotByCardId(side, i, 0, 0);
    return 1;
   }
  }
 }
 return 0;
}
