#include "../game/ov002_duel.h"

typedef struct {
    u16 f_0;
    u16 f_2;
} Self02210104;
struct Arg { u16 id; u16 side:1; u16 rest:15; u16 low:2; u16 blocked:1; u16 high:13; };

extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern int func_ov002_02210014(Self02210104 *self, int unused1);
int func_ov002_0222c2ec(struct Arg *self, int arg1) {
    Ov002_AddPlayerEffect(self->side, self->id, 1, 0);
    if (!self->blocked) {
        if (data_ov002_022cf08c.players[self->side & 1].slots[10].active == 0) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[10].card.id != 0x175e) return 0;
        return func_ov002_02210014((Self02210104 *)self, arg1);
    }
    return 0;
}
