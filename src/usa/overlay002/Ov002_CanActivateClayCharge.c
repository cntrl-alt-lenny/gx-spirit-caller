/* Require kind 0x12, a matching side, zero at battle offset 8 and card 0x18a8 in that slot. */
#include "ov002_core.h"

extern int Ov002_SlotMatchesCardId(int a, int b, int c);

int Ov002_CanActivateClayCharge(void *arg0) {
    struct Ov002Self *self = (struct Ov002Self *)arg0;
    u16 h;
    int field6;
    int v;

    h = *(u16 *)((char *)arg0 + 2);
    field6 = (unsigned int)(h << 0x14) >> 0x1a;
    if (field6 == 0x12
        && *(int *)(gOv002_Battle + 0x8) == 0
        && *(int *)(gOv002_Battle + 0x4) == self->b0) {
        v = Ov002_SlotMatchesCardId(*(int *)(gOv002_Battle + 0x4),
                                 *(int *)(gOv002_Battle + 0x20), 0x18a8);
        if (v != 0) return 1;
    }
    return 0;
}
