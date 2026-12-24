#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 side : 1;
    u16 idx : 5;
    u16 pad2 : 10;
    u16 pad4 : 6;
    u16 want : 9;
    u16 pad4b : 1;
} Obj;

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_0221b4bc(Obj *self, int unused1) {
    int side = self->side;
    int idx = self->idx;
    Ov002CardWord *slot = &data_ov002_022cf08c.players[side & 1].slots[idx].card;
    if (self->want != slot->index * 2 + slot->player) {
        return 0;
    }
    if (data_ov002_022cf08c.players[side & 1].slots[idx].active != 0) {
        Ov002_QueueAddSlotEffect(side, idx, self->f0, 4, 1);
    }
    return 0;
}
