#include "ov002_core.h"

typedef unsigned short u16;

extern int Ov002_GetSlotType(int player, int slot);

int Ov002_CanActivateBarkOfDarkRuler(struct Ov002Self *self) {
    u16 s2 = *(u16 *)((char *)self + 2);
    unsigned int field6 = ((unsigned int)(s2 << 20)) >> 26;
    if (field6 != 0x14)
        goto ret0;

    if (*(int *)(gOv002_Battle + 8) != 0)
        return 0;

    if (*(int *)(gOv002_Battle + 0) == self->b0) {
        if (Ov002_GetSlotType(*(int *)(gOv002_Battle + 0), *(int *)(gOv002_Battle + 0x1c)) == 3)
            return 1;
    }

    if (*(int *)(gOv002_Battle + 4) == self->b0) {
        if (Ov002_GetSlotType(*(int *)(gOv002_Battle + 4), *(int *)(gOv002_Battle + 0x20)) == 3)
            return 1;
    }

ret0:
    return 0;
}
