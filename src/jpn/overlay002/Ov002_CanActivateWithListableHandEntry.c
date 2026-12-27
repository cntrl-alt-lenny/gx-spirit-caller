#include "ov002_core.h"

typedef unsigned short u16;

extern char data_ov002_022cf098[];
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateWithListableHandEntry(struct Ov002Self *self) {
    u16 s2 = *(u16 *)((char *)self + 2);
    int bit0 = (int)(((unsigned int)(s2 << 31)) >> 31);
    int off = (bit0 & 1) * 0x868;
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf098 + off);
    unsigned int i;
    for (i = 0; i < count; i++) {
        if (Ov002_CountListableCards(bit0, self->f0, i) != 0)
            return 1;
        s2 = *(u16 *)((char *)self + 2);
        bit0 = (int)(((unsigned int)(s2 << 31)) >> 31);
        count = *(unsigned int *)((char *)data_ov002_022cf08c + (bit0 & 1) * 0x868 + 0xc);
    }
    return 0;
}
