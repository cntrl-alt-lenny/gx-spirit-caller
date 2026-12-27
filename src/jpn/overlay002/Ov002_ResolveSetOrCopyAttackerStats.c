#include "../game/ov002_duel.h"

struct Ov002Self {
 u16 f0;
 u16 side:1; u16 idx:5; u16 kind:6; u16 pad2:4;
 u16 pad4:6; u16 value:9; u16 pad5:1;
};

extern int gOv002_Battle[];
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);
extern int func_ov002_021c9ccc(int player);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void func_ov002_021d6ba8(struct Ov002Self *self, int player, int idx);
int Ov002_ResolveSetOrCopyAttackerStats(struct Ov002Self *self) {
 int out[11];
 int side, idx, value;
 Ov002Slot *slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->idx];
 if (self->value != slot->card.index * 2 + slot->card.player) return 0;
 if (data_ov002_022cf08c.players[self->side & 1].slots[self->idx].active == 0) return 0;
 if (self->kind == 5) {
  value = Ov002_GetSlotEffectValue(self->side, self->idx, 0x1472);
  side = ((struct Ov002Self *)self)->side;
  if ((unsigned char)value == side && func_ov002_021c9ccc(side) != 0)
   func_ov002_021d6ba8(self, self->side, self->idx);
 } else {
  side = gOv002_Battle[0];
  idx = gOv002_Battle[7];
  if (data_ov002_022cf08c.players[side & 1].slots[idx].card.id != 0 && data_ov002_022cf08c.players[side & 1].slots[idx].active != 0) {
   Ov002_ComputeCardStats(side, idx, out);
   value = out[5];
   if (value > 0xffff) value = 0xffff;
   Ov002_QueueAddSlotEffect(self->side, self->idx, self->f0, 3, (u16)value);
   value = out[6];
   if (value > 0xffff) value = 0xffff;
   Ov002_QueueAddSlotEffect(self->side, self->idx, self->f0, 3, (u16)value);
  }
 }
 return 0;
}
