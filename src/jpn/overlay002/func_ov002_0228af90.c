#include "../game/ov002_duel.h"

struct node { u16 id; u16 side:1; u16 rest:15; u16 pad4; u16 count:8; u16 rest6:8; u16 arr8[5]; u16 f18; };
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectFitsSlot(struct node *a0, int a1, int a2);

int func_ov002_0228af90(struct node *self, struct node *other) {
 int pair, side, slot;
 int result;
 if (other == 0) return 0;
 if (other->side == self->side) return 0;
 if (other->count == 1) {
  pair = Ov002_GetTargetSlot(other, 0);
  if ((u8)((u16)pair >> 8) <= 10) {
   pair = Ov002_GetTargetSlot(other, 0);
   side = (u8)pair;
   slot = (u8)((u16)pair >> 8);
   if (Ov002_EffectFitsSlot(self, side, slot)) {
    u16 save1 = data_ov002_022cf08c.players[side & 1].slots[slot].active;
    u16 save2 = data_ov002_022cf08c.players[side & 1].slots[slot].value;
    data_ov002_022cf08c.players[side & 1].slots[slot].active = 0;
    data_ov002_022cf08c.players[side & 1].slots[slot].value = 1;
    result = Ov002_EffectFitsSlot(other, side, slot);
    data_ov002_022cf08c.players[side & 1].slots[slot].active = save1;
    data_ov002_022cf08c.players[side & 1].slots[slot].value = save2;
    if (!result) return 1;
   }
  }
 }
 return 0;
}
