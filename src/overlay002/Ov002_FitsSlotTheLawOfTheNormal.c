#include "ov002_core.h"

extern int Ov002_IsNormalMonsterInSlot(int player, int idx);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotTheLawOfTheNormal(int unused0, int player, int idx) {
    struct Ov002Slot *slot;
    int row;

    if (idx >= 5) {
        return 0;
    }

    row = (player & 1) * 0x868;
    slot = (struct Ov002Slot *)(data_ov002_022cf16c + row + 0x30 + idx * 20);
    if (slot->id == 0) {
        return 0;
    }
    if (*(u16 *)(data_ov002_022cf1a4 + row + idx * 20) == 0) {
        return 0;
    }
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0) {
        return 0;
    }
    if (Ov002_GetSlotLevel(player, idx) <= 2) {
        return 1;
    }
    return 0;
}
