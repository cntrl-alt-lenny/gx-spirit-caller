#include "../game/ov002_duel.h"

struct Self {
 u16 f0;
 u16 side:1; u16 idx:5; u16 pad2:10;
 u16 pad4:6; u16 value:9; u16 pad5:1;
 u16 pad6:8; u16 flag:8;
 u16 f8;
};

extern int Ov002_IsZoneFreeIncludingBattle(int side, int idx);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
int func_ov002_0223a2c0(struct Self *self) {
 Ov002CardWord *slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->idx].card;
 int idx;
 if (self->value != slot->index * 2 + slot->player) return 0;
 if (data_ov002_022cf08c.players[self->side & 1].slots[self->idx].active == 0) return 0;
 if (self->flag != 0) {
  idx = (self->f8 >> 8) & 0xff;
  if (Ov002_IsZoneFreeIncludingBattle(self->side, idx) != 0) {
   Ov002_QueueCommand((u16)((self->side ? 0x8000 : 0) | 0x3d),
    (u16)((u8)self->side | ((u8)self->idx << 8)),
    (u16)((u8)self->side | ((u8)idx << 8)), 0);
  }
 }
 return 0;
}
