#include "../game/ov002_duel.h"

struct Ov002Self {
 u16 a;
 u16 side:1; u16 slot:5; u16 pad2:10;
 u16 pad4:6; u16 key:9; u16 pad5:1;
 u16 pad6:8; u16 count:8;
};

extern int Ov002_IsTargetStillThere(void *self, int idx, void *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
int Ov002_ResolveXingZhenHu(struct Ov002Self *self) {
 unsigned int local;
 int i;
 Ov002Slot *row = data_ov002_022cf08c.players[self->side & 1].slots;
 if (self->key != row[self->slot].card.index * 2 + row[self->slot].card.player) return 0;
 for (i = 0; i < self->count; i++) {
  if (Ov002_IsTargetStillThere(self, i, &local) != 0) {
   int a = (int)local & 0xff;
   int b = ((unsigned short)local >> 8) & 0xff;
   if (Ov002_EffectStillFitsSlot((int)self, a, b) != 0) {
    func_ov002_021d5918(self, a, b, (u16)((u8)self->side | ((u8)self->slot << 8)), 0x16, 0);
   }
  }
 }
 return 0;
}
