#include "ov002_core.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsCardProhibited(int, int);

int Ov002_GetSlotCardIdBeforeAliases(int player, int idx) {
    char *row = (char *)data_ov002_022cf16c + (player & 1) * 0x868 + idx * 20;
    int val = ((struct Ov002Slot *)(row + 0x30))->id;
    if (idx > 4)
        goto ret_val;
    if (val != 0x1a74)
        goto ret_val;
    val = Ov002_GetSlotEffectValue(player, idx, val);
    if (val == -1)
        goto ret_const;
    if (Ov002_IsCardProhibited(val, -1) == 0)
        goto ret_val;
ret_const:
    return 0x1a74;
ret_val:
    return val;
}
