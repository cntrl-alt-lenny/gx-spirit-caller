#include "../game/ov002_duel.h"

typedef struct {
 u16 f0;
 u16 flag0:1; u16 field:5; u16 rest2:10;
 u16 unused4:6; u16 value:9; u16 rest4:1;
 u16 pad6[3]; u16 mode;
} Card021c1e44;
typedef Card021c1e44 Card;

extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
extern int Ov002_IsCardActiveAt(int player, int slot, int id);
int Ov002_FitsSlotOwnOtherOrEnemyDestruction(Card *self, int player, int idx) {
 if (self->mode != 0) {
  if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
  if (player == self->flag0) return 0;
  if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
  if (func_ov002_021c1fa4(self, player, idx, 1) == 0) return 0;
  if (idx <= 4) {
   if (Ov002_IsCardActiveAt(player, idx, 0x1434) != 0) return 0;
  }
 } else {
  if (self->flag0 != player) return 0;
  if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
  if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 +
      data_ov002_022cf08c.players[player & 1].slots[idx].card.player == self->value) return 0;
  if (idx <= 4) {
   if (Ov002_IsCardActiveAt(player, idx, 0x1434) != 0) return 0;
  }
 }
 return 1;
}
