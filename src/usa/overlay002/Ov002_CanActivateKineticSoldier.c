#include "ov002_core.h"

extern int Ov002_GetSlotType(int player, int slot);

struct SelfF2Bits { u16 bit0:1; u16 field5:5; u16 rest:10; };

int Ov002_CanActivateKineticSoldier(void *self) {
    struct SelfF2Bits *bits = (struct SelfF2Bits *)((char *)self + 2);
    if (*(int *)(gOv002_Battle + 0x0) == bits->bit0 &&
        *(int *)(gOv002_Battle + 0x1c) == bits->field5) {
        return Ov002_GetSlotType(*(int *)(gOv002_Battle + 0x4), *(int *)(gOv002_Battle + 0x20)) == 0xf;
    }
    if (*(int *)(gOv002_Battle + 0x4) == bits->bit0 &&
        *(int *)(gOv002_Battle + 0x20) == bits->field5) {
        return Ov002_GetSlotType(*(int *)(gOv002_Battle + 0x0), *(int *)(gOv002_Battle + 0x1c)) == 0xf;
    }
    return 0;
}
