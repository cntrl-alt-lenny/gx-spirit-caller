#include "../game/ov002_duel.h"

typedef struct {
    u16 f_0;
    u16 f_2;
} Self02210104;
extern int func_ov002_02210014(Self02210104 *self, int unused1);

struct Entry {
    u16 f0;
    u16 side : 1;
    u16 index : 5;
    u16 rest : 10;
    u16 low : 6;
    u16 value : 9;
    u16 high : 1;
};

int func_ov002_02236bd4(struct Entry *self, int unused1) {
    Ov002Slot *row = &data_ov002_022cf08c.players[self->side & 1].slots[self->index];
    if (self->value != row->card.index * 2 + row->card.player) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].slots[self->index].active == 0) return 0;
    return func_ov002_02210014((Self02210104 *)self, unused1);
}
