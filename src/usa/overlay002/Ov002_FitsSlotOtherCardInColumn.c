#include "../game/ov002_duel.h"

struct node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:4;
 u16 pad4:6; u16 val:9; u16 rest:1;
};

static inline Ov002Slot *getEntry(int player, int idx) {
 return &data_ov002_022cf08c.players[player & 1].slots[idx];
}
int Ov002_FitsSlotOtherCardInColumn(struct node *self, int player, int idx) {
 if (getEntry(player, idx)->card.id == 0) return 0;
 if (idx >= 10) return 0;
 if (getEntry(player, idx)->card.index * 2 + getEntry(player, idx)->card.player == self->val) return 0;
 if (player == self->owner) {
  return idx % 5 == self->slot % 5;
 }
 return idx % 5 == 4 - self->slot % 5;
}
