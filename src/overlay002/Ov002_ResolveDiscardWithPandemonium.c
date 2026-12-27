#include "ov002_core.h"
extern char data_ov002_022cf26c[];
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov002_ResolveDiscardWithPandemonium(struct Ov002Self *self) {
    int b0 = self->b0;
    int off = (b0 & 1) * 0x868;
    unsigned short v = *(unsigned short *)(data_ov002_022cf26c + off);
    if (v == 0) return 0;
    if (((struct Ov002Slot *)(data_ov002_022cf16c + off + 0xf8))->id != 0x169f) return 0;
    Ov002_RequestRandomDiscard(1 - b0, 1, 3);
    return 0;
}
