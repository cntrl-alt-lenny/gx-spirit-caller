#include "../game/ov002_duel.h"

struct Self {
 u16 id;
 u16 side:1; u16 index:5; u16 rest2:10;
 u16 rest4:6; u16 value:9; u16 pad4:1;
 char pad6[14];
 u32 rest14:9; u32 flag:1; u32 field:4; u32 tail:18;
};

extern int func_ov002_022574ac(void *arg0, int arg1);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
int func_ov002_0221ac18(struct Self *self, int arg1) {
 Ov002CardWord *slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->index].card;
 if (self->value != slot->player + (slot->index << 1)) return 0;
 if (data_ov002_022cf08c.players[self->side & 1].slots[self->index].active == 0) return 0;
 if (func_ov002_022574ac(self, arg1) == 0) return 0;
 func_ov002_021de3c0((int)self, self->flag, self->field);
 return 0;
}
