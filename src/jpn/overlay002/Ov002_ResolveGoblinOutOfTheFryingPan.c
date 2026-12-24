#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Self02236814Arg {
    char _pad[2];
    u16 b0 : 1;
    u16 idx5 : 5;
    u16 _rest2 : 10;
    u16 _fbit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 _pad45 : 2;
    u16 val9 : 9;
    u16 _pad15 : 1;
};

extern void func_ov002_021d8814(int player, int idx, int value);
extern int Ov002_ReturnSlotToHand(int a, int b, int c);

int Ov002_ResolveGoblinOutOfTheFryingPan(int arg0, struct Self02236814Arg *self) {
    Ov002CardWord *row;

    self->bit1 = 1;
    self->bit2 = self->bit1;
    self->bit3 = self->bit2;

    row = &data_ov002_022cf08c.players[self->b0 & 1].slots[self->idx5].card;
    if (row->index * 2 + row->player == self->val9) {
        func_ov002_021d8814(self->b0, self->idx5, self->val9);
        Ov002_ReturnSlotToHand(arg0, self->b0, self->idx5);
    }
    return 0;
}
