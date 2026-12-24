#include "../game/ov002_duel.h"

struct Arg {
    u16 f0;
    u16 side : 1;
    u16 slot : 5;
    u16 rest : 10;
    u16 low : 6;
    u16 value : 9;
    u16 high : 1;
};

extern int Ov002_ReturnSlotToDeck(int a, int b, int c);
int func_ov002_02238bc4(struct Arg *p) {
    int side = p->side;
    int slot = p->slot;
    Ov002CardWord *entry = &data_ov002_022cf08c.players[side & 1].slots[slot].card;
    if (p->value != (entry->index * 2 + entry->player)) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) return 0;
    Ov002_ReturnSlotToDeck((int)p, side, slot);
    return 0;
}
