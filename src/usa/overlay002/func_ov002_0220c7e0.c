#include "../game/ov002_duel.h"

typedef struct {
    u16 pad;
    u16 side : 1;
    u16 slot : 5;
} Arg;

extern int func_ov002_021ff230(Arg *a, int b);

int func_ov002_0220c7e0(Arg *a, int b)
{
    u32 side = a->side & 1;

    if ((data_ov002_022cf08c.players[side].slots[11].flags >> 0x13) & 1) {
        return 0;
    }
    if (data_ov002_022cf08c.players[side].slots[a->slot].value != 0) {
        return 0;
    }
    return func_ov002_021ff230(a, b);
}
