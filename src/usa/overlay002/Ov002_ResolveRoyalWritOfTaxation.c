#include "ov002_core.h"

extern char data_ov002_022d0d8c[];

extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_AddPlayerEffect(unsigned int player, unsigned short f0, unsigned int k,
        unsigned int fld);

struct Slot518 {
    unsigned int id     : 13;
    unsigned int flag13 : 1;
    unsigned int _pad   : 8;
    unsigned int sub    : 8;
    unsigned int _pad2  : 2;
};

int Ov002_ResolveRoyalWritOfTaxation(struct Ov002Self *self) {
    int state = CE288->f_5a8;

    if (state == 0x7f)
        goto case_7f;

    if (state == 0x80) {
        if (*(int *)((char *)data_ov002_022cf098 + ((1 - self->b0) & 1) * 0x868) == 0)
            return 0;
        Ov002_RequestRandomHandChoice(1 - self->b0, 0);
        return 0x7f;
    }

    goto default_case;

case_7f:
    {
        u16 idx = *(u16 *)((char *)data_ov002_022d0d8c + 0xb0);
        struct Slot518 *slot = (struct Slot518 *)((char *)data_ov002_022cf08c + ((1 - self->b0) & 1) * 0x868 + 0x120 + idx * 4);
        int want2 = slot->sub * 2 + slot->flag13;
        int id = slot->id;

        Ov002_QueueShowHandCard(1 - self->b0, want2);
        Ov002_AddPlayerEffect(self->b0, self->f0, 0x11, (u16)id);
        return 0;
    }

default_case:
    return 0;
}
